# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Git packing policy and workspace maintenance.'''

import json

from pathlib import Path

import pytest

from edgacknowledg.forge.workspace import Workspaces

from conftest import Origin, git, pull_request_info
from fakes import REPOSITORY, FakeForge


async def test_packing_policy_on_existing_clone_and_worktree(
                                      tmp_path: Path,
                                      origin: Origin,
                                      forge: FakeForge,
                                      monkeypatch: pytest.MonkeyPatch) -> None:
  headers = ['X-Test-One: one', 'X-Test-Two: two']
  monkeypatch.setattr(forge, 'git_http_headers', lambda: headers)
  home = tmp_path / 'home'
  workspaces = Workspaces(home, forge)
  head = origin.push_pull_request(1, {'README': 'changed\n'})
  info = pull_request_info(1, head, origin.main_sha)
  await workspaces.fetch_pull_request(info)
  clone = workspaces.clone_dir(REPOSITORY)
  # Model a clone created before the service had a packing policy.
  for key, value in (
      ('maintenance.auto', 'true'),
      ('pack.threads', '16'),
      ('pack.windowMemory', '0'),
      ('pack.deltaCacheSize', '0'),
      ('gc.bigPackThreshold', '0')):
    git(clone, 'config', key, value)
  workspaces = Workspaces(home, forge)
  worktree = await workspaces.checkout(
    info,
    'review',
    'head',
    head,
    ['/README']
  )
  for directory in (clone, worktree):
    for key, expected in (
        ('pack.threads', 16),
        ('pack.windowMemory', 0),
        ('pack.deltaCacheSize', 0),
        ('gc.bigPackThreshold', 0)):
      result = await workspaces.git(
        'config', '--int', '--get', key,
        cwd = directory
      )
      assert int(result.stdout) == expected
    result = await workspaces.git(
      'config', '--bool', '--get', 'maintenance.auto',
      cwd = directory
    )
    assert result.stdout.strip() == 'false'
    result = await workspaces.git(
      'config', '--get-all', 'http.extraHeader',
      cwd = directory
    )
    assert result.stdout.splitlines() == headers


async def test_service_gc_still_packs(tmp_path: Path,
                                     forge: FakeForge,
                                     monkeypatch: pytest.MonkeyPatch) -> None:
  workspaces = Workspaces(tmp_path / 'home', forge)
  clone = workspaces.clone_dir(REPOSITORY)
  clone.mkdir(parents = True)
  git(clone, 'init', '--quiet', '--bare')
  git(clone, 'config', 'gc.autoDetach', 'false')
  git(clone, 'config', 'gc.autoPackLimit', '1')
  # Two small packs exceed the threshold and must still be consolidated.
  for index in range(2):
    blob = await workspaces.git(
      'hash-object', '-w', '--stdin',
      git_dir = clone,
      stdin = f"blob {index}\n"
    )
    await workspaces.git(
      'update-ref', f"refs/tags/blob-{index}", blob.stdout.strip(),
      git_dir = clone
    )
    await workspaces.git(
      'pack-objects', str(clone / 'objects' / 'pack' / 'pack'),
      git_dir = clone,
      stdin = blob.stdout
    )
  assert len(list((clone / 'objects' / 'pack').glob('*.pack'))) == 2
  # A fetch's automatic maintenance must not consolidate them.
  await workspaces.git(
    'fetch', '--quiet', str(forge.origin), 'HEAD:refs/heads/main',
    git_dir = clone
  )
  assert len(list((clone / 'objects' / 'pack').glob('*.pack'))) == 2
  # Trace the real GC and its children to verify the scoped configuration.
  trace = tmp_path / 'git-trace.json'
  git_env = workspaces._git_env

  def traced_git_env() -> dict[str, str]:
    env = git_env()
    env['GIT_TRACE2_EVENT'] = str(trace)
    env['GIT_TRACE2_CONFIG_PARAMS'] = (
      'pack.threads,pack.windowMemory,pack.deltaCacheSize,gc.bigPackThreshold'
    )
    return env

  monkeypatch.setattr(workspaces, '_git_env', traced_git_env)
  await workspaces.collect_garbage(REPOSITORY, 1)
  assert len(list((clone / 'objects' / 'pack').glob('*.pack'))) == 1
  events = [json.loads(line) for line in trace.read_text().splitlines()]
  pack_sids = {
    event['sid'] for event in events
    if event['event'] == 'cmd_name' and event['name'] == 'pack-objects'
  }
  assert len(pack_sids) != 0
  for sid in pack_sids:
    settings = {
      event['param']: event['value'] for event in events
      if event['event'] == 'def_param' and event['sid'] == sid
    }
    assert settings == {
      'pack.threads': '1',
      'pack.windowmemory': '32m',
      'pack.deltacachesize': '32m',
      'gc.bigpackthreshold': '256m',
    }
  await workspaces.git('fsck', '--full', git_dir = clone)
  await workspaces.collect_garbage(REPOSITORY, 0)
  assert not clone.exists()
