# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Run checked-in rematerialization cases and generated robustness inputs.'''

import json
import os
import shutil
import subprocess
import sys
import tarfile

from pathlib import Path

import edgtest
import pytest

DEV_TOOLS = Path(__file__).resolve().parents[1]
COMMAND = 'cpfe -DTEST_NUMBER=1 Test_name.c'


def git(cwd: Path, *args: str) -> None:
  subprocess.run(
    ['git', *args],
    cwd = cwd,
    check = True,
    capture_output = True,
    env = {
      'PATH': os.environ['PATH'],
      'HOME': str(cwd),
      'GIT_CONFIG_NOSYSTEM': '1',
      'GIT_AUTHOR_NAME': 'Test',
      'GIT_AUTHOR_EMAIL': 'test@example.com',
      'GIT_COMMITTER_NAME': 'Test',
      'GIT_COMMITTER_EMAIL': 'test@example.com',
    }
  )


def source(test: str = 'a') -> dict[str, str]:
  return {f"tests/suite/{test}.sft.cpp": '//type:cp\nint x;\n'}


def recording(config: str, output: str) -> dict[str, str]:
  prefix = 'default' if config == 'root' else config
  return {f"tests/suite/.a.rto/{prefix}.1.1.txt": COMMAND + '\n' + output}


class RematerializedRun:
  def __init__(self, path: Path, test_home: Path,
               process: subprocess.CompletedProcess[str]) -> None:
    self.path = path
    self.test_home = test_home
    self.process = process

  def archive(self, config: str,
               test: str = 'a') -> edgtest.runtest.RunTestOutput:
    path = (self.path / config / 'suite' / f"{test}.sft.cpp").with_suffix(
      edgtest.runtest.RUN_TEST_OUTPUT_SUFFIX
    )
    return edgtest.runtest.RunTestOutput(path)

  def output(self, config: str, *, test: str = 'a', case: int = 1,
              command: int = 1) -> str:
    with self.archive(config, test) as output:
      return ''.join(output.command_output(case, command))

  def diff(self, config: str, test: str = 'a') -> str:
    with self.archive(config, test) as output:
      return ''.join(output.combined_static_diff())

  def changed_tests(self, config: str) -> list[str]:
    changes = edgtest.find_changes_files(self.path)
    if config not in changes:
      return []
    return changes[config].read_text().splitlines()


class Rematerializer:
  def __init__(self, path: Path) -> None:
    self.path = path

  def run_case(self, case: Path) -> RematerializedRun:
    home = self.path / 'tests'
    shutil.copytree(case / 'before', home)
    return self._run(home, case / 'input.diff')

  def run(self, *, before: dict[str, str | None],
          after: dict[str, str | None],
          check: bool = True) -> RematerializedRun:
    repo = self.path / 'repo'
    home = repo / 'tests'
    home.mkdir(parents = True)
    git(repo, 'init', '--quiet', '--initial-branch=main')
    config = {
      'default_config': 'root',
      'config': {'c': {'variants': [
        {'name': 'root'},
        {'name': 'parent'},
        {'name': 'child'},
      ]}},
      'inheritance': {'child': 'parent'},
    }
    initial = {'.edgy/config.json': json.dumps(config), **source(), **before}
    for label, files in (('base', initial), ('change', after)):
      for name, content in files.items():
        path = home / name
        if content is None:
          path.unlink()
        else:
          path.parent.mkdir(parents = True, exist_ok = True)
          path.write_text(content, encoding = 'utf-8')
      git(repo, 'add', '-A')
      git(repo, 'commit', '--quiet', '-m', label)
    diff = self.path / 'pr.diff'
    # Preserve whitespace in the diff, including trailing context lines.
    diff.write_text(subprocess.run(
      ['git', 'diff', '--no-renames', '--no-color',
       'HEAD~1', 'HEAD', '--', 'tests'],
      cwd = repo,
      check = True,
      capture_output = True,
      text = True
    ).stdout)
    # The service applies the pull request's diff to its base revision.
    git(repo, 'checkout', '--quiet', 'HEAD~1')
    return self._run(home, diff, check = check)

  def _run(self, home: Path, diff: Path, *,
           check: bool = True) -> RematerializedRun:
    runs = self.path / 'runs'
    timestamp = '2026.01.02-03.04.05'
    process = subprocess.run(
      [sys.executable, str(DEV_TOOLS / 'bin/edg-rematerialize-test-run'),
       '--runs-dir', str(runs), '--run-timestamp', timestamp, str(diff)],
      cwd = home.parent,
      env = {
        **os.environ,
        'EDG_TEST_HOME': str(home),
        'PYTHONPATH': str(DEV_TOOLS / 'pylibs'),
      },
      capture_output = True,
      text = True
    )
    if check:
      assert process.returncode == 0, process.stdout + process.stderr
    return RematerializedRun(runs / timestamp, home, process)


def describe_run(directory: Path) -> str:
  '''List every directory and file, expanding run archives into text.

  Only archive packaging is discarded: compression, member order, timestamps,
  and ownership. Member names and contents are compared in full.
  '''
  entries: dict[str, str] = {}
  for path in sorted(directory.rglob('*')):
    name = path.relative_to(directory).as_posix()
    if path.is_dir():
      entries[name + '/'] = ''
    elif edgtest.runtest.is_rt_tar_path(path):
      # Both supported compression modes describe the same logical archive.
      if name.endswith('.gz'):
        name = name[:-3]
      entries[name + '/'] = ''
      with tarfile.open(path) as archive:
        for member in archive.getmembers():
          assert member.isfile(), member.name
          handle = archive.extractfile(member)
          assert handle is not None
          with handle:
            entries[f"{name}/{member.name}"] = handle.read().decode('utf-8')
    else:
      entries[name] = path.read_bytes().decode('utf-8')

  sections = []
  for name, content in sorted(entries.items()):
    if content != '' and not content.endswith('\n'):
      content += '\n\\ No newline at end of file\n'
    sections.append(f"=== {name} ===\n{content}")
  return '\n'.join(sections)


@pytest.fixture
def rematerializer(tmp_path: Path) -> Rematerializer:
  return Rematerializer(tmp_path)
