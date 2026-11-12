# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''The files of a test home that a run of one configuration can read.

A run with a given configuration reads every test source, but only some of the
per-configuration files:

  - recordings (in a test's .<bare>.rto/ directory): the configuration's own
    recordings and its ancestors', ending at the default's "default."
    recordings (see edgtest.TestFileSystem);
  - expectations/<config>/ and flakey-tests/<config>/: the configuration's own
    expectation directories along its chain; flaky-test behavior is unchanged.

hash_test_inputs hashes just those files, so that, e.g., re-recording a test
for one configuration doesn't change the hash for the others.  It reads git
trees and the configuration blob only, never test file contents.

Keep this in sync with how edgy selects these files.
'''

import hashlib
import json
import shutil
import subprocess

from pathlib import Path, PurePosixPath
from typing import Set

from edgtest import TestFileSystem

TOOL_PATH_GIT = shutil.which('git')

_PER_CONFIG_DIRS = ('expectations', 'flakey-tests')

def hash_test_inputs(test_home: Path, config: str, *,
                     rev: str = 'HEAD') -> str:
  '''Return a SHA-256 hex digest of the files in test_home (as of rev) that a
  run of config can read.

  The digest covers each such file's mode, blob hash, and path, plus the name
  of every per-configuration directory (edgy requires each configured one to
  exist, so removing another configuration's directory changes the digest).'''
  assert TOOL_PATH_GIT is not None, 'git is required'
  config_blob = subprocess.run(
    [TOOL_PATH_GIT, 'show', f"{rev}:./.edgy/config.json"],
    cwd = test_home,
    stdout = subprocess.PIPE,
    check = True
  ).stdout
  test_fs = TestFileSystem(test_home, config = json.loads(config_blob))
  listing = subprocess.run(
    [TOOL_PATH_GIT, 'ls-tree', '-r', '-z', rev, '--', '.'],
    cwd = test_home,
    stdout = subprocess.PIPE,
    check = True
  ).stdout

  digest = hashlib.sha256()
  per_config_dirs: Set[str] = set()
  for entry in listing.split(b'\0'):
    if not entry:
      continue
    # Each entry is "<mode> <type> <object>\t<path>", with the path relative
    # to test_home.
    info, _, raw_path = entry.partition(b'\t')
    path = PurePosixPath(raw_path.decode('utf-8', errors = 'surrogateescape'))
    if len(path.parts) >= 3 and path.parts[0] in _PER_CONFIG_DIRS:
      per_config_dirs.add(f"{path.parts[0]}/{path.parts[1]}")
    if test_fs.is_input_for_config(path, config):
      digest.update(info + b'\t' + raw_path + b'\0')
  for name in sorted(per_config_dirs):
    digest.update(f"dir\t{name}\0".encode('utf-8', errors = 'surrogateescape'))
  return digest.hexdigest()
