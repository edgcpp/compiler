# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''On-disk workspaces: clones, worktrees, run directories, artifacts.

Disk use is kept small because pull requests may stay open for a long time:

- One bare, partial (blobless) clone per repository, shared by every review
  of it, fetching only the refs the open pull requests need.
- Per-review worktrees with sparse checkouts listing individual tests (a
  single test directory can hold thousands of unrelated tests), created
  only when a section needs them.
- Run directories are swapped in by rename and deleted once superseded.

Everything taken from a pull request or a CI artifact is untrusted:

- Clones check symlinks out as plain files holding the link's target
  (``core.symlinks=false``) and fsck what they fetch, so no worktree holds a
  link a pull request committed; ``check_plain_tree`` verifies that after
  every checkout, and checks what sandboxed commands write too.
- Paths are checked for symlinks before the service writes through them.
- Archives are size-capped and may not contain links or escaping paths.
'''

import asyncio
import base64
import codecs
import logging
import os
import re
import secrets
import shutil
import stat
import struct
import urllib.parse
import zipfile

from dataclasses import dataclass
from pathlib import Path, PurePosixPath
from typing import IO, Callable, Iterable, Optional, Sequence

import edgtest
import edgutil

from edgacknowledg.budget import Budget, BudgetExceeded
from edgacknowledg.forge import Forge, PullRequestInfo
from edgacknowledg.forge.config import (
  DEFAULT_MAX_ARTIFACT_DIRECTORY_BYTES,
  DEFAULT_MAX_ARTIFACT_ENTRIES,
  DEFAULT_MAX_DIFF_BYTES,
  DEFAULT_MAX_PATTERNS,
)
from edgacknowledg.forge.runner.roles import BUILD_STAGING_DIR, REVIEWS_DIR
from edgtest.runtest import get_bare_name

_log = logging.getLogger(__name__)

# Test file extensions (see edgtest.TEST_EXTENSIONS).
_TEST_EXTENSIONS = ('sft.cpp', 'sft.c', 'mft.cpp', 'mft.c')

_DIFF_HEADER = re.compile(r'^diff --git a/(.*) b/(.*)$')

# Paths every review worktree needs: the test home's configuration and
# expectations (both small).
_TEST_HOME_PATTERNS = ('/tests/.edgy/', '/tests/expectations/')

BENCH_BASELINE_PATTERNS = ('/benchmarks/baselines/',)

# Seconds a git process being stopped has to clean up (e.g. remove its lock
# files) before it is killed; well within docker stop's default 10.
_TERMINATE_ALLOWANCE = 5.0

# The most output a git command run for its result (not one whose output
# goes to a sink) may have; far more than a rev-parse or for-each-ref of a
# pull request's refs has.
_MAX_GIT_OUTPUT_BYTES = 16 * 1024 * 1024
# How much of a git command's stderr is kept (the rest is read, and
# dropped): a fetch relays what the remote says, which needn't be short.
_MAX_GIT_STDERR_BYTES = 64 * 1024


class WorkspaceError(Exception):
  '''Raised when a workspace operation fails or input is unsafe.'''


class UnsafeArchiveError(WorkspaceError):
  '''Raised for an artifact that is too large or has unsafe entries.'''


class _OutputTooLarge(Exception):
  '''Raised when a process's output is over its limit (it is stopped).'''


@dataclass(frozen = True)
class GitResult:
  returncode: int
  stdout: str
  stderr: str


def _escape_pattern(path: str) -> str:
  '''Escape gitignore-style pattern characters in a literal path.'''
  return re.sub(r'([\\*?\[\]!#])', r'\\\1', path)


def patterns_for_test(test_path: PurePosixPath) -> list[str]:
  '''Sparse-checkout patterns for one test (a repository-relative path such
  as 'tests/tests/suite/dir/name.sft.cpp'): the test file and its recordings
  (where the test runner keeps them, '.<bare name>.rto'), or the whole
  directory of a multi-file test. At most two, each about as long as the
  path, however it is named (see config.DEFAULT_MAX_PATTERNS).
  '''
  directory = _escape_pattern(str(test_path.parent))
  if '.mft.' in test_path.name:
    return [f"/{directory}/"]
  bare_name = _escape_pattern(get_bare_name(test_path))
  return [
    f"/{_escape_pattern(str(test_path))}",
    f"/{directory}/.{bare_name}.rto/",
  ]


def _patterns_for_changed_test_file(path: PurePosixPath) -> list[str]:
  '''Patterns covering a changed file under tests/tests/ and the test(s) it
  belongs to (mirroring edg-rematerialize-test-run's lookup).
  '''
  for index, part in enumerate(path.parts):
    if part.startswith('.') and part.endswith('.rto'):
      # A recording: '<dir>/.<base>.rto/...' belongs to '<dir>/<base>.*'.
      test_dir = _escape_pattern(str(PurePosixPath(*path.parts[:index])))
      base_name = _escape_pattern(part[1:-len('.rto')])
      return [
        f"/{test_dir}/.{base_name}.rto/",
        f"/{test_dir}/{base_name}.*",
      ]
  if any(path.name.endswith(f".{ext}") for ext in _TEST_EXTENSIONS):
    return patterns_for_test(path)
  # An associated file of a multi-file test; those live in the test's own
  # directory.
  return [f"/{_escape_pattern(str(path.parent))}/"]


def _add_patterns(patterns: dict[str, None],
                  more: list[str],
                  max_patterns: int) -> None:
  '''Add ``more`` to ``patterns`` (an ordered set), within
  ``max_patterns``.
  '''
  patterns.update(dict.fromkeys(more))
  if len(patterns) > max_patterns:
    raise WorkspaceError(
      f"more than {max_patterns} sparse-checkout patterns (too many tests; "
      f"max_sparse_patterns)"
    )


def changes_patterns(diff: IO[str],
                     *,
                     max_patterns: int = DEFAULT_MAX_PATTERNS) -> list[str]:
  '''Sparse-checkout patterns for rematerializing the diff (of tests/) read
  from ``diff`` on the base tree: the test home and every affected test; at
  most ``max_patterns``.
  '''
  patterns = dict.fromkeys(_TEST_HOME_PATTERNS)
  current_suite: Optional[str] = None
  limit = edgutil.MAX_LINE_CHARS
  for piece, at_line_start in edgutil.iter_line_pieces(diff, limit + 1):
    # Only whole lines within edgutil.MAX_LINE_CHARS matter: no header or
    # expectation line is longer, and a longer one (e.g. of a recording) is
    # passed over in pieces, never held whole.
    if not at_line_start:
      continue
    text_length = len(piece) - (1 if piece.endswith('\n') else 0)
    if text_length > limit:
      continue
    line = piece.rstrip('\n')
    match = _DIFF_HEADER.match(line)
    if match is not None:
      path = PurePosixPath(match.group(1))
      current_suite = None
      if path.parts[:2] == ('tests', 'tests'):
        _add_patterns(
          patterns,
          _patterns_for_changed_test_file(path),
          max_patterns
        )
      elif (path.parts[:2] == ('tests', 'expectations') and
            path.suffix == '.log'):
        # Expectation lines name tests relative to the suite, so its name is
        # part of the patterns of each (see config.DEFAULT_MAX_PATTERNS). A
        # file whose name no suite may have (e.g. too long) names no tests.
        if edgtest.is_valid_suite_name(path.stem):
          current_suite = path.stem
      continue
    if current_suite is None or line.startswith(('---', '+++')):
      continue
    if line.startswith(('-', '+')):
      test_name = line[1:].split(':')[0].strip()
      if test_name:
        _add_patterns(
          patterns,
          patterns_for_test(
            PurePosixPath('tests', 'tests', current_suite, test_name)
          ),
          max_patterns
        )
  return list(patterns)


def failures_patterns(test_ids: Iterable[str],
                      *,
                      max_patterns: int = DEFAULT_MAX_PATTERNS) -> list[str]:
  '''Sparse-checkout patterns for serving CI results naming ``test_ids``
  ('<suite>/<path>', as in .elist files), plus bench baselines; at most
  ``max_patterns``.
  '''
  patterns = dict.fromkeys([*_TEST_HOME_PATTERNS, *BENCH_BASELINE_PATTERNS])
  for test_id in test_ids:
    test_path = PurePosixPath('tests', 'tests', test_id)
    if '..' in test_path.parts or test_path.is_absolute():
      continue
    _add_patterns(patterns, patterns_for_test(test_path), max_patterns)
  return list(patterns)


def ensure_real_directory(root: Path, relative: PurePosixPath) -> Path:
  '''Create ``root/relative`` one component at a time, refusing to go
  through anything that isn't a real directory (e.g. a symlink a pull
  request committed in place of 'tests/runs').
  '''
  current = root
  for part in relative.parts:
    if part in ('', '.', '..'):
      raise WorkspaceError(f"invalid path component in {relative}")
    current = current / part
    try:
      mode = os.lstat(current).st_mode
    except FileNotFoundError:
      current.mkdir()
      continue
    if not stat.S_ISDIR(mode):
      raise WorkspaceError(f"{current} is not a real directory")
  return current


def require_real_directory(root: Path, relative: PurePosixPath) -> Path:
  '''Return ``root/relative`` after checking that every component of it
  below ``root`` is a real directory (not a symlink); create nothing.
  '''
  current = root
  for part in relative.parts:
    if part in ('', '.', '..'):
      raise WorkspaceError(f"invalid path component in {relative}")
    current = current / part
    try:
      mode = os.lstat(current).st_mode
    except FileNotFoundError:
      raise WorkspaceError(f"{current} does not exist") from None
    if not stat.S_ISDIR(mode):
      raise WorkspaceError(f"{current} is not a real directory")
  return current


def require_real_directory_under(root: Path, path: Path) -> Path:
  '''``require_real_directory`` for an absolute ``path`` that must lie
  (lexically) under ``root``.
  '''
  try:
    relative = path.relative_to(root)
  except ValueError:
    raise WorkspaceError(f"{path} is not under {root}") from None
  return require_real_directory(root, PurePosixPath(*relative.parts))


def check_plain_tree(root: Path, *, allow_hard_links: bool = True) -> None:
  '''Raise ``WorkspaceError`` unless everything under ``root`` is a real
  directory or a regular file: no symlinks, FIFOs, sockets, or devices
  (and, unless ``allow_hard_links``, no regular file with other links).

  Run over trees that untrusted content shaped (worktrees, sandbox output)
  before anything outside a sandbox reads them.
  '''
  def check(path: Path) -> None:
    info = os.lstat(path)
    if stat.S_ISDIR(info.st_mode):
      return
    if not stat.S_ISREG(info.st_mode):
      raise WorkspaceError(f"{path} is not a regular file or directory")
    if not allow_hard_links and info.st_nlink > 1:
      raise WorkspaceError(f"{path} is hard-linked")

  def raise_error(error: OSError) -> None:
    raise error

  check(root)
  for directory, dirs, files in os.walk(root, onerror = raise_error):
    for name in [*dirs, *files]:
      check(Path(directory, name))


def remove_tree(path: Path) -> None:
  '''Remove a directory tree (without following symlinks), if present.'''
  try:
    mode = os.lstat(path).st_mode
  except FileNotFoundError:
    return
  if stat.S_ISDIR(mode):
    shutil.rmtree(path)
  else:
    path.unlink()


class _Budget:
  '''What extracting an artifact may still spend: bytes, and entries.'''
  def __init__(self, max_bytes: int, max_entries: int) -> None:
    self.byte_budget = Budget(max_bytes)
    self.entry_budget = Budget(max_entries)

  def spend(self, count: int) -> None:
    try:
      self.byte_budget.spend(count)
    except BudgetExceeded as ex:
      raise UnsafeArchiveError(
        'artifact exceeds the extracted size limit'
      ) from ex

  def count_entry(self) -> None:
    try:
      self.entry_budget.spend(1)
    except BudgetExceeded as ex:
      raise UnsafeArchiveError(
        f"artifact has more than {self.entry_budget.limit} entries "
        f"(max_artifact_entries)"
      ) from ex


def _central_directory_size(zip_path: Path) -> Optional[int]:
  '''The size of ``zip_path``'s central directory, as its end records give
  it (found as zipfile finds them); ``None`` if it has none.
  '''
  # The end of central directory record (22 bytes, then a comment of up to
  # 64 KiB), maybe preceded by a ZIP64 locator (20 bytes) and record (56).
  with open(zip_path, 'rb') as handle:
    size = handle.seek(0, os.SEEK_END)
    start = max(0, size - (22 + 0xFFFF + 20 + 56))
    handle.seek(start)
    tail = handle.read()
  # Too short for an end record (and for the search's bound, which would
  # count from the end).
  if len(tail) < 22:
    return None
  end = tail.rfind(b'PK\x05\x06', 0, len(tail) - 22 + 4)
  if end < 0:
    return None
  directory_size: int = struct.unpack_from('<I', tail, end + 12)[0]
  locator = end - 20
  if locator >= 56 and tail[locator:locator + 4] == b'PK\x06\x07':
    record = locator - 56
    if tail[record:record + 4] == b'PK\x06\x06':
      directory_size = struct.unpack_from('<Q', tail, record + 40)[0]
  return directory_size


def extract_artifact(
      zip_path: Path, destination: Path, *, max_bytes: int,
      max_entries: int = DEFAULT_MAX_ARTIFACT_ENTRIES,
      max_directory_bytes: int = DEFAULT_MAX_ARTIFACT_DIRECTORY_BYTES) -> None:
  '''Safely extract a CI artifact zip into the (new, empty) ``destination``.

  Rejects absolute or escaping paths and symlinks, and a zip whose central
  directory is over ``max_directory_bytes``, and stops once more than
  ``max_bytes`` would be written, or ``max_entries`` zip entries made.
  Inner tarballs are checked when opened by a reviewer.
  '''
  directory_size = _central_directory_size(zip_path)
  if directory_size is not None and directory_size > max_directory_bytes:
    raise UnsafeArchiveError(
      f"artifact's central directory is over {max_directory_bytes} bytes "
      f"(max_artifact_directory_bytes)"
    )
  budget = _Budget(max_bytes, max_entries)
  try:
    with zipfile.ZipFile(zip_path) as archive:
      for info in archive.infolist():
        budget.count_entry()
        name = info.filename
        member_path = PurePosixPath(name)
        if (member_path.is_absolute() or '\\' in name or
            any(part in ('..', '') for part in member_path.parts)):
          raise UnsafeArchiveError(f"unsafe path in artifact: {name!r}")
        if stat.S_ISLNK(info.external_attr >> 16):
          raise UnsafeArchiveError(f"symlink in artifact: {name!r}")

        if info.is_dir():
          ensure_real_directory(destination, member_path)
          continue
        parent = ensure_real_directory(destination, member_path.parent)
        target = parent / member_path.name
        with archive.open(info) as source, open(target, 'xb') as sink:
          while True:
            chunk = source.read(1024 * 1024)
            if not chunk:
              break
            budget.spend(len(chunk))
            sink.write(chunk)
  except zipfile.BadZipFile as ex:
    raise UnsafeArchiveError('artifact is not a valid zip archive') from ex


class Workspaces:
  '''Clones and worktrees under ``home`` for one forge; a diff (``diff``)
  may be at most ``max_diff_bytes``.
  '''

  def __init__(self,
               home: Path,
               forge: Forge,
               *,
               max_diff_bytes: int = DEFAULT_MAX_DIFF_BYTES) -> None:
    self._home = home
    self._forge = forge
    self._max_diff_bytes = max_diff_bytes
    self._repos_dir = home / 'repos' / forge.name
    self._reviews_dir = home / REVIEWS_DIR
    self._locks: dict[str, asyncio.Lock] = {}

  @property
  def reviews_dir(self) -> Path:
    return self._reviews_dir

  @property
  def build_staging_dir(self) -> Path:
    '''Where builds write (the builder runner sees the review trees only
    read-only); what they write is checked, then moved into a review.
    '''
    return self._home / BUILD_STAGING_DIR

  def clone_dir(self, repository: str) -> Path:
    return self._repos_dir / f"{urllib.parse.quote(repository, safe = '')}.git"

  def review_dir(self, review_id: object) -> Path:
    return self._reviews_dir / str(review_id)

  def lock(self, repository: str) -> asyncio.Lock:
    '''The lock serializing git operations on ``repository``'s clone.'''
    return self._locks.setdefault(repository, asyncio.Lock())

  def _git_env(self) -> dict[str, str]:
    env = {
      'PATH': os.environ.get('PATH', '/usr/bin:/bin'),
      'HOME': str(self._home),
      'LC_ALL': 'C',
      'GIT_TERMINAL_PROMPT': '0',
      'GIT_CONFIG_NOSYSTEM': '1',
      'GIT_CONFIG_GLOBAL': os.devnull,
    }
    # Leave maintenance to collect_garbage, rather than triggering it on
    # fetches (including lazy blob fetches from worktrees). Apply to every
    # command and its children, including operations on existing clones.
    settings = [
      ('maintenance.auto', 'false'),
    ]
    # Pass credentials through the environment (GIT_CONFIG_*) rather than
    # the command line, where other users could see them.
    settings.extend(
      ('http.extraHeader', header) for header in self._forge.git_http_headers()
    )
    env['GIT_CONFIG_COUNT'] = str(len(settings))
    for index, (key, value) in enumerate(settings):
      env[f"GIT_CONFIG_KEY_{index}"] = key
      env[f"GIT_CONFIG_VALUE_{index}"] = value
    return env

  async def git(self,
                *args: str,
                git_dir: Optional[Path] = None,
                cwd: Optional[Path] = None,
                stdin: Optional[str] = None,
                check: bool = True,
                max_output: Optional[int] = None,
                stdout_sink: Optional[Callable[[bytes], None]] = None
                ) -> GitResult:
    '''Run git; with ``stdout_sink``, its output goes there as it comes,
    rather than into the result, and may be at most ``max_output`` bytes
    (it is stopped, and ``_OutputTooLarge`` raised, beyond: the caller
    knows which limit that is). Without, its output goes into the result,
    and may be at most ``_MAX_GIT_OUTPUT_BYTES`` (``WorkspaceError``
    beyond). Only the start of its stderr is kept.
    '''
    command = ['git']
    if git_dir is not None:
      command += ['--git-dir', str(git_dir)]
    command += list(args)
    process = await asyncio.create_subprocess_exec(
      *command,
      stdin = (
        asyncio.subprocess.PIPE if stdin is not None
        else asyncio.subprocess.DEVNULL
      ),
      stdout = asyncio.subprocess.PIPE,
      stderr = asyncio.subprocess.PIPE,
      cwd = cwd,
      env = self._git_env()
    )
    stdin_bytes = stdin.encode() if stdin is not None else None
    if stdout_sink is None:
      assert max_output is None
      collected = bytearray()
      try:
        stderr = await _communicate_bounded(
          process,
          _MAX_GIT_OUTPUT_BYTES,
          collected.extend,
          stdin_bytes
        )
      except _OutputTooLarge:
        raise WorkspaceError(
          f"git {' '.join(args)} wrote over {_MAX_GIT_OUTPUT_BYTES} bytes"
        ) from None
      stdout = bytes(collected)
    else:
      assert max_output is not None
      stderr = await _communicate_bounded(
        process,
        max_output,
        stdout_sink,
        stdin_bytes
      )
      stdout = b''
    assert process.returncode is not None
    result = GitResult(
      process.returncode,
      stdout.decode(errors = 'replace'),
      stderr.decode(errors = 'replace')
    )
    if check and result.returncode != 0:
      raise WorkspaceError(
        f"git {' '.join(args)} failed ({result.returncode}): "
        f"{result.stderr.strip()}"
      )
    return result

  async def _ensure_clone(self, repository: str) -> Path:
    clone_dir = self.clone_dir(repository)
    if clone_dir.exists():
      return clone_dir
    _log.info('creating a clone of %s', repository)
    self._repos_dir.mkdir(parents = True, exist_ok = True)
    staging = clone_dir.with_name(
      f"{clone_dir.name}.tmp-{secrets.token_hex(4)}"
    )
    await self.git('init', '--quiet', '--bare', str(staging))
    for key, value in (
        ('core.repositoryformatversion', '1'),
        ('remote.origin.url', self._forge.clone_url(repository)),
        # Blobless: blobs are fetched on demand for the files a sparse
        # checkout or diff actually needs.
        ('remote.origin.promisor', 'true'),
        ('remote.origin.partialclonefilter', 'blob:none'),
        ('extensions.partialClone', 'origin'),
        # Each worktree keeps its own sparse-checkout configuration.
        ('extensions.worktreeConfig', 'true'),
        ('core.hooksPath', os.devnull),
        # Check symlinks out as plain files holding their target, so a pull
        # request can't plant a link for the service to read through.
        ('core.symlinks', 'false'),
        # Reject malformed trees ('..' or '.git' components and the like).
        ('transfer.fsckObjects', 'true'),
        ('fetch.fsckObjects', 'true'),
        ('gc.autoDetach', 'false')):
      await self.git('config', key, value, git_dir = staging)
    # With per-worktree configuration, core.bare must be per-worktree too,
    # or the linked worktrees inherit it and stop working (git-worktree(1)).
    await self.git('config', '--unset', 'core.bare', git_dir = staging)
    await self.git(
      'config', '--worktree', 'core.bare', 'true',
      git_dir = staging
    )
    staging.rename(clone_dir)
    return clone_dir

  async def fetch_pull_request(self, info: PullRequestInfo) -> tuple[str, str]:
    '''Fetch the pull request's head and base branch; return their SHAs.'''
    async with self.lock(info.repository):
      clone_dir = await self._ensure_clone(info.repository)
      refs = f"refs/forge/{info.number}"
      await self.git(
        'fetch', '--quiet', '--no-tags', '--filter=blob:none', 'origin',
        f"+{info.fetch_ref}:{refs}/head",
        f"+refs/heads/{info.base_ref}:{refs}/base",
        git_dir = clone_dir
      )
      head = await self.git('rev-parse', f"{refs}/head", git_dir = clone_dir)
      base = await self.git('rev-parse', f"{refs}/base", git_dir = clone_dir)
      return head.stdout.strip(), base.stdout.strip()

  async def fetch_commit(self, info: PullRequestInfo, sha: str) -> bool:
    '''Fetch an arbitrary commit (e.g. the merge commit CI tested); return
    whether the forge provided it.
    '''
    async with self.lock(info.repository):
      clone_dir = await self._ensure_clone(info.repository)
      exists = await self.git(
        'cat-file', '-e', f"{sha}^{{commit}}",
        git_dir = clone_dir,
        check = False
      )
      if exists.returncode == 0:
        return True
      result = await self.git(
        'fetch', '--quiet', '--no-tags', '--filter=blob:none', 'origin',
        f"+{sha}:refs/forge/{info.number}/tested",
        git_dir = clone_dir,
        check = False
      )
      return result.returncode == 0

  async def merge_base(self, repository: str, base: str, head: str) -> str:
    async with self.lock(repository):
      result = await self.git(
        'merge-base', base, head,
        git_dir = self.clone_dir(repository)
      )
      return result.stdout.strip()

  async def diff(self,
                 repository: str,
                 base: str,
                 head: str,
                 paths: Sequence[str],
                 handle: IO[bytes]) -> None:
    '''Write the diff of ``paths`` from ``base`` to ``head`` to ``handle``
    as it comes (it may be large): UTF-8, with what isn't replaced (U+FFFD).
    '''
    decoder = codecs.getincrementaldecoder('utf-8')(errors = 'replace')
    async with self.lock(repository):
      # Decoded and encoded again so that what isn't UTF-8 is replaced:
      # the builder's edg-rematerialize-test-run (and changes_patterns)
      # read it as UTF-8 text, and the Changes section's fingerprint
      # (the file's) stays what it was when the diff was decoded whole.
      # Incrementally, so a character split between chunks survives.

      written = 0

      def write(chunk: bytes) -> None:
        nonlocal written
        decoded = decoder.decode(chunk).encode()
        written += len(decoded)
        if written > self._max_diff_bytes:
          raise _OutputTooLarge()
        handle.write(decoded)

      try:
        await self.git(
          'diff',
          '--no-renames',
          '--no-color',
          '--no-ext-diff',
          '--no-textconv',
          base,
          head,
          '--',
          *paths,
          git_dir = self.clone_dir(repository),
          max_output = self._max_diff_bytes,
          stdout_sink = write
        )
        # Finish decoding: bytes the decoder still holds (a character the
        # output ended in the middle of) are written too, replaced.
        decoded = decoder.decode(b'', final = True).encode()
        if written + len(decoded) > self._max_diff_bytes:
          raise _OutputTooLarge()
        handle.write(decoded)
      except _OutputTooLarge:
        raise WorkspaceError(
          f"the diff is over {self._max_diff_bytes} bytes "
          f"(max_diff_bytes)"
        ) from None

  async def checkout(self,
                     info: PullRequestInfo,
                     review_id: object,
                     name: str,
                     sha: str,
                     patterns: Sequence[str]) -> Path:
    '''Check ``sha`` out sparsely (only ``patterns``) into the review's
    ``name`` worktree, creating it if needed; return the worktree root.

    Untracked run directories in the worktree are left alone. The result
    holds only real directories and regular files (``WorkspaceError``
    otherwise).
    '''
    async with self.lock(info.repository):
      clone_dir = await self._ensure_clone(info.repository)
      review_dir = ensure_real_directory(
        self._reviews_dir.parent,
        PurePosixPath(self._reviews_dir.name, str(review_id))
      )
      worktree = review_dir / name
      if not os.path.lexists(worktree):
        await self.git(
          'worktree', 'add', '--quiet', '--no-checkout', '--detach',
          str(worktree), sha,
          git_dir = clone_dir
        )
      await self.git(
        'sparse-checkout', 'set', '--no-cone', '--stdin',
        cwd = worktree,
        stdin = ''.join(f"{pattern}\n" for pattern in patterns)
      )
      await self.git('reset', '--quiet', '--hard', sha, cwd = worktree)
      await asyncio.to_thread(check_plain_tree, worktree)
      return worktree

  async def remove_review(self,
                          info: PullRequestInfo,
                          review_id: object) -> None:
    '''Remove a review's worktrees and directory, and the pull request's
    fetched refs.
    '''
    async with self.lock(info.repository):
      clone_dir = self.clone_dir(info.repository)
      review_dir = self.review_dir(review_id)
      if clone_dir.exists():
        if review_dir.is_dir():
          for worktree in review_dir.iterdir():
            if (worktree / '.git').is_file():
              await self.git(
                'worktree', 'remove', '--force', '--force', str(worktree),
                git_dir = clone_dir,
                check = False
              )
        refs = await self.git(
          'for-each-ref', '--format=%(refname)',
          f"refs/forge/{info.number}/",
          git_dir = clone_dir
        )
        for ref in refs.stdout.split():
          await self.git('update-ref', '-d', ref, git_dir = clone_dir)
      remove_tree(review_dir)
      if clone_dir.exists():
        await self.git('worktree', 'prune', git_dir = clone_dir)

  async def collect_garbage(self, repository: str, open_count: int) -> None:
    '''Delete ``repository``'s clone once no open pull request uses it
    (``open_count`` comes from the database, so a pull request without a
    worktree yet still keeps it); otherwise let git tidy it up.
    '''
    async with self.lock(repository):
      clone_dir = self.clone_dir(repository)
      if not clone_dir.exists():
        return
      if open_count == 0:
        _log.info('removing the clone of %s (no open pull requests)',
                  repository)
        remove_tree(clone_dir)
        return
      await self.git('worktree', 'prune', git_dir = clone_dir)
      # Keep repacking's delta search and cache small in the container,
      # and avoid routinely repacking large packs. These do not cap RSS.
      await self.git(
        '-c',
        'pack.threads=1',
        '-c',
        'pack.windowMemory=32m',
        '-c',
        'pack.deltaCacheSize=32m',
        '-c',
        'gc.bigPackThreshold=256m',
        'gc',
        '--auto',
        '--quiet',
        git_dir = clone_dir
      )


async def _read_start(stream: asyncio.StreamReader, keep: int) -> bytes:
  '''Read ``stream`` to its end; return its first ``keep`` bytes (the rest
  is dropped as it comes).
  '''
  kept = bytearray()
  while chunk := await stream.read(64 * 1024):
    kept += chunk[:max(0, keep - len(kept))]
  return bytes(kept)


async def _write_stdin(process: asyncio.subprocess.Process,
                       data: bytes) -> None:
  '''Write ``data`` to ``process``'s stdin, then close it.'''
  assert process.stdin is not None
  try:
    process.stdin.write(data)
    await process.stdin.drain()
  except (BrokenPipeError, ConnectionResetError):
    # It exited without reading it all; its exit status tells.
    pass
  finally:
    process.stdin.close()


async def _communicate_bounded(process: asyncio.subprocess.Process,
                               limit: int,
                               sink: Callable[[bytes], None],
                               stdin: Optional[bytes] = None) -> bytes:
  '''Pass ``process``'s stdout to ``sink`` as it comes, in chunks (none held
  here), having written ``stdin`` (if any) to it; return the start of its
  stderr (``_MAX_GIT_STDERR_BYTES``) once it exits. Should its stdout be
  over ``limit`` bytes, it is stopped, and ``_OutputTooLarge`` raised.
  Should this be canceled (or fail), it is stopped too, rather than left
  writing to a pipe no one reads.
  '''
  assert process.stdout is not None and process.stderr is not None
  reading_stderr = asyncio.create_task(
    _read_start(process.stderr, _MAX_GIT_STDERR_BYTES)
  )
  writing_stdin = (
    asyncio.create_task(_write_stdin(process, stdin))
    if stdin is not None else None
  )
  size = 0
  try:
    while chunk := await process.stdout.read(64 * 1024):
      size += len(chunk)
      if size > limit:
        raise _OutputTooLarge()
      sink(chunk)
    if writing_stdin is not None:
      await writing_stdin
    stderr = await reading_stderr
    await process.wait()
    return stderr
  except BaseException:
    await edgutil.async_terminate_within(process, _TERMINATE_ALLOWANCE)
    raise
  finally:
    reading_stderr.cancel()
    if writing_stdin is not None:
      writing_stdin.cancel()


def basic_auth_header(user: str, password: str) -> str:
  '''An HTTP Basic 'Authorization' header (as git's http.extraHeader).'''
  token = base64.b64encode(f"{user}:{password}".encode()).decode()
  return f"Authorization: Basic {token}"
