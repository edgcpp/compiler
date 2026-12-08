# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Large inputs, archive streaming, and provider integration checks.'''

import shutil

from pathlib import Path
from typing import Any

import pytest

import edgtest
import edgutil
import edgacknowledg.client.test as test_provider

from edgacknowledg import RequestTags, encode_message, message
from edgacknowledg.client.shared import SandboxContext

from rematerialize_helpers import (
  COMMAND,
  Rematerializer,
  recording,
  rematerializer,
  source,
)


class FakeChannel:
  '''Delivers one provider request and collects the replies.'''

  def __init__(self, request: Any) -> None:
    self.request = encode_message(request)
    self.sent: list[Any] = []

  async def recv(self) -> str:
    return self.request

  async def send(self, reply: Any) -> None:
    self.sent.append(reply)


def test_huge_recording_lines_pass_through(
                                       rematerializer: Rematerializer) -> None:
  huge = 'h' * (5 * edgutil.MAX_LINE_CHARS)
  run = rematerializer.run(
    before = recording('root', 'old output\n'),
    after = recording('root', huge + '\n')
  )
  assert run.output('child') == huge + '\n'
  assert f"+{huge}\n" in run.diff('child')


def test_huge_expectation_lines_are_rejected(
                                       rematerializer: Rematerializer) -> None:
  run = rematerializer.run(
    before = {'expectations/root/suite.log': ''},
    after = {'expectations/root/suite.log':
      'a.sft.cpp:cp:-DTEST_NUMBER=1:FAIL:' +
      'r' * edgutil.MAX_LINE_CHARS + '\n'},
    check = False
  )
  assert run.process.returncode == 1
  assert (
    'tests/expectations/root/suite.log: a changed line is longer than'
  ) in run.process.stderr


def test_archive_streaming_matches_whole_output(
                                       rematerializer: Rematerializer) -> None:
  run = rematerializer.run(
    before = recording('root', 'old output\n'),
    after = recording('root', 'new output\n')
  )
  with run.archive('child') as output:
    for limit in (len('--- Expected Output\n'), 1000):
      assert ''.join(
        piece for piece, _ in output.iter_static_diff_pieces(limit)
      ) == run.diff('child')
      assert ''.join(
        piece for piece, _ in output.iter_raw_output_pieces(limit)
      ) == ''.join(output.combined_raw_output())


@pytest.mark.asyncio
async def test_curr_diff_is_shown_and_compared(
      rematerializer: Rematerializer, monkeypatch: pytest.MonkeyPatch) -> None:
  # Emulate a non-UTF-8 locale for text reads without an explicit encoding.
  def locale_open(file: Any, mode: str = 'r', **kwargs: Any) -> Any:
    if 'b' not in mode:
      kwargs.setdefault('encoding', 'ascii')
    return open(file, mode, **kwargs)

  monkeypatch.setattr(test_provider, 'open', locale_open, raising = False)
  run = rematerializer.run(
    before = recording('root', 'old output\n'),
    after = recording('root', 'new output\n')
  )
  context = SandboxContext(run.path.parent.parent)
  handler = test_provider.TestSourceHandler(
    'Test',
    'test',
    context,
    context.subpath(run.test_home),
    context.subpath(run.path)
  )

  async def show_curr_diff(
      configs: tuple[str, ...] = ('root', 'child')
      ) -> dict[str, Any]:
    channel = FakeChannel(message(
      RequestTags.TEST_SHOW_CURR_DIFF,
      value = {
        'id': '(root) suite/a.sft.cpp',
        'configs': list(configs),
        'reviewer_id': 'r',
      }
    ))
    await handler.handle_request(channel)  # type: ignore[arg-type]
    [reply] = channel.sent
    response: dict[str, Any] = reply['v']['client_response']
    return response

  # Observed against the run's (the pull request's) recordings, which it
  # was made from: no difference.
  response = await show_curr_diff()
  assert response['content'] == ''
  assert 'divergent_configs' not in response

  # Recordings changed since: the difference is shown, the same for both
  # configurations (the other uses the default recording).
  recordings = run.path / 'patched-tests' / 'suite' / '.a.rto'
  (recordings / 'default.1.1.txt').write_text(
    COMMAND + '\nnewer café output\n',
    encoding = 'utf-8'
  )
  response = await show_curr_diff()
  assert response['content'] == (
    '--- Expected Output\n'
    '+++ Observed Output\n'
    '# cpfe -DTEST_NUMBER=1 Test_name.c\n'
    '@@ -1 +1 @@\n'
    '-newer café output\n'
    '+new output\n'
  )
  assert 'divergent_configs' not in response

  # A recording of its own makes the other configuration's differ.
  (recordings / 'child.1.1.txt').write_text(
    COMMAND + '\nnew output\n'
  )
  response = await show_curr_diff()
  assert '-newer café output\n+new output' in response['content']
  assert response['divergent_configs'] == ['child']

  compared: list[Path] = []
  original_cmp = test_provider.filecmp.cmp

  def cmp(first: Path, second: Path, *, shallow: bool) -> bool:
    compared.append(second)
    return original_cmp(first, second, shallow = shallow)

  monkeypatch.setattr(test_provider.filecmp, 'cmp', cmp)
  await show_curr_diff(
    ('root', 'child', 'child')
  )
  assert len(compared) == 2
  assert compared[0] != compared[1]


def test_review_discovers_changed_tests_and_their_archives(
                                       rematerializer: Rematerializer) -> None:
  run = rematerializer.run(
    before = {
      **source('unchanged'),
      **recording('root', 'old output\n'),
    },
    after = recording('root', 'new output\n')
  )
  found = sorted(
    path.relative_to(run.path).as_posix()
    for path in edgtest.walk_rt_file_directory(
      run.path,
      diff_algorithm = edgtest.DiffDiscMode.EDGY_CHANGES,
      do_replays_dir_detection = True
    )
  )
  expected = []
  for config in ('root', 'parent', 'child'):
    assert run.changed_tests(config) == ['suite/a.sft.cpp']
    with run.archive(config) as output:
      expected.append(output.path.relative_to(run.path).as_posix())
  assert found == sorted(expected)


@pytest.mark.asyncio
@pytest.mark.parametrize('case', [
  'delete-test-source-only',
  'delete-test-with-recordings-and-expectations',
  'delete-test-without-recordings',
])
async def test_deleted_test_remains_reviewable(
                          rematerializer: Rematerializer, case: str) -> None:
  run = rematerializer.run_case(
    Path(__file__).with_name('rematerialize_cases') / case
  )
  expected_source = (run.test_home / 'tests/suite/a.sft.cpp').read_text()
  # Exercise review after the checkout no longer contains the old test.
  shutil.rmtree(run.test_home / 'tests')
  context = SandboxContext(run.path.parent.parent)
  handler = test_provider.TestSourceHandler(
    'Test - Changes',
    'changes',
    context,
    context.subpath(run.test_home),
    context.subpath(run.path)
  )

  async def request(tag: str, **fields: Any) -> dict[str, Any]:
    channel = FakeChannel(message(
      tag,
      value = {'reviewer_id': 'r', **fields}
    ))
    await handler.handle_request(channel)  # type: ignore[arg-type]
    [reply] = channel.sent
    assert reply['t'] == tag
    return reply['v']['client_response']

  response = await request(RequestTags.TEST_LIST_STATUSES)
  groups = response['statuses'][0]['statuses']['suite/a.sft.cpp']['groups']
  assert sorted(config for group in groups for config in group['configs']) == [
    'child', 'parent', 'root',
  ]
  assert all(
    line['status'] == 'DELETED' and line['qualifier'] == '-'
    for group in groups for line in group['lines']
  )
  if case == 'delete-test-with-recordings-and-expectations':
    assert sorted(group['configs'] for group in groups) == [
      ['child', 'parent'],
      ['root'],
    ]

  response = await request(
    RequestTags.TEST_SHOW_SOURCE,
    id = 'suite/a.sft.cpp'
  )
  assert response['content'] == expected_source
  response = await request(
    RequestTags.TEST_SHOW_SOURCE,
    id = 'suite/a.sft.cpp',
    line = 2,
    context = 0
  )
  assert 'int a;' in response['content']

  for config in ('root', 'parent', 'child'):
    test_id = f"({config}) suite/a.sft.cpp"
    assert 'suite/a.sft.cpp' in run.changed_tests(config)
    response = await request(RequestTags.TEST_SHOW_RAW_OUTPUT, id = test_id)
    with run.archive(config) as output:
      assert response['content'] == ''.join(output.combined_raw_output())
    if case == 'delete-test-with-recordings-and-expectations':
      expected_output = 'A\n' if config == 'root' else 'parent A\n'
      assert run.output(config) == expected_output
    response = await request(RequestTags.TEST_SHOW_CURR_DIFF, id = test_id)
    assert response['content'].startswith('Deleted test.')
