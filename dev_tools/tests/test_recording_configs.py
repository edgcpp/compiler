# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Exercise the recording configuration CI check against real Git revisions.'''

import json
import os
import subprocess
import sys

from pathlib import Path

import pytest

from rematerialize_helpers import DEV_TOOLS, git


def write(repo: Path, name: str, content: str) -> None:
  path = repo / name
  path.parent.mkdir(parents = True, exist_ok = True)
  path.write_text(content, encoding = 'utf-8')


@pytest.fixture
def repo(tmp_path: Path) -> Path:
  git(tmp_path, 'init', '--quiet', '--initial-branch=main')
  write(tmp_path, 'tests/.edgy/config.json', json.dumps({
    'default_config': 'root',
    'config': {'c': {'variants': [{'name': 'root'}, {'name': 'parent'}]}},
  }))
  write(tmp_path, 'tests/tests/suite/.a.rto/default.1.1.txt', 'cpfe\nold\n')
  git(tmp_path, 'add', '-A')
  git(tmp_path, 'commit', '--quiet', '-m', 'base')
  return tmp_path


def check(repo: Path) -> subprocess.CompletedProcess[str]:
  git(repo, 'add', '-A')
  git(repo, 'commit', '--quiet', '-m', 'change')
  return invoke(repo)


def invoke(repo: Path) -> subprocess.CompletedProcess[str]:
  return subprocess.run(
    [sys.executable, str(DEV_TOOLS / 'bin/edg-check-recording-configs'),
     'HEAD~1', 'HEAD'],
    cwd = repo,
    env = {**os.environ, 'PYTHONPATH': str(DEV_TOOLS / 'pylibs')},
    capture_output = True,
    text = True
  )


@pytest.mark.parametrize('name,valid', [
  ('default.2.1.txt', True),
  ('parent.1.1.txt', True),
  ('parent.1.matches.txt', True),
  ('default.1.matches.txt', True),
  ('retired.1.1.txt', False),
  ('retired.1.matches.txt', False),
  ('unknown.with.dots.1.1.txt', False),
  ('root.1.1.txt', False),
  ('notes.txt', False),
  ('parent.future-format', True),
])
def test_added_recording_prefix(repo: Path, name: str, valid: bool) -> None:
  path = f"tests/tests/suite/.a.rto/{name}"
  write(repo, path, 'cpfe\nnew\n')
  result = check(repo)
  assert result.returncode == (0 if valid else 1), result.stderr
  if not valid:
    assert path in result.stderr
    assert 'invalid recording configuration' in result.stderr


def test_variant_and_recording_can_be_added_together(repo: Path) -> None:
  config_path = repo / 'tests/.edgy/config.json'
  config = json.loads(config_path.read_text())
  config['config']['c']['variants'].append({'name': 'child'})
  config_path.write_text(json.dumps(config))
  write(repo, 'tests/tests/suite/.a.rto/child.1.1.txt', 'cpfe\nnew\n')
  result = check(repo)
  assert result.returncode == 0, result.stderr
  # The check must read the committed head configuration, not local changes.
  config_path.write_text('{}')
  assert invoke(repo).returncode == 0


def test_rename_to_unknown_prefix_is_checked(repo: Path) -> None:
  directory = repo / 'tests/tests/suite/.a.rto'
  (directory / 'default.1.1.txt').rename(directory / 'retired.1.1.txt')
  result = check(repo)
  assert result.returncode == 1
  assert 'retired.1.1.txt' in result.stderr


def test_deleting_recording_is_allowed(repo: Path) -> None:
  (repo / 'tests/tests/suite/.a.rto/default.1.1.txt').unlink()
  result = check(repo)
  assert result.returncode == 0, result.stderr
