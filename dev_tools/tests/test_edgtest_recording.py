# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Recording publication, shared scheduling, and private run traversal.'''

import asyncio
import contextlib
import io
import os
import shutil
import subprocess
import sys
import tempfile
import textwrap
import threading
import unittest

from pathlib import Path
from types import SimpleNamespace
from unittest import mock

import edgtest
import edgutil

from edgtest.exec import (
  _finalize_test_recordings,
  finalize_test_recordings
)
from test_edgtest_inheritance import DEFAULT, filesystem, load_tool



class RecordingFixture(unittest.TestCase):
  def setUp(self):
    temporary = tempfile.TemporaryDirectory()
    self.addCleanup(temporary.cleanup)
    self.home = Path(temporary.name)
    self.fs = filesystem(home = self.home)
    self.test = self.home / 'tests/s/t.sft.cpp'
    self.run = self.home / 'custom-runs/run'
    self.recording_staging_dir = self.home / 'staging'

  def write(self, path, body = b'cmd\nshared\n'):
    path.parent.mkdir(parents = True, exist_ok = True)
    path.write_bytes(body)
    return path

  def baseline(self, name, body = b'cmd\nshared\n'):
    return self.write(self.fs.get_recordings_dir(self.test) / name, body)

  def prepare_recording_staging(self):
    staging_dir = self.recording_staging_dir
    staging_dir.mkdir(parents = True, exist_ok = True)
    return staging_dir

  def _finalize_test_recordings(self):
    _finalize_test_recordings(
      self.fs,
      self.test,
      self.recording_staging_dir
    )



class RecordingTests(RecordingFixture):
  def test_standalone_recording_uses_temporary_directory(self):
    tool = load_tool('edg-run-test')
    outside = self.write(self.home / 'outside/t.sft.cpp', b'')
    staging_paths = []

    async def execute(test_fs, test_path, **kwargs):
      staging_dir = kwargs['recording_dir']
      self.assertTrue(staging_dir.is_dir())
      self.assertNotIn(self.run, staging_dir.parents)
      staging_paths.append(staging_dir)
      self.write(staging_dir / 'default.1.1.txt')
      return []

    def run_loop(callback):
      async def run():
        await callback(asyncio.get_running_loop())
      asyncio.run(run())

    with mock.patch.dict(
      tool,
      _find_cpfe = lambda: self.home / 'cpfe',
      run_test = execute,
      load_build_constants = mock.AsyncMock(return_value = {})
    ):
      with mock.patch.object(
        edgtest,
        'TestFileSystem',
        return_value = self.fs
      ), mock.patch.object(
        edgutil,
        'run_asyncio_loop',
        run_loop
      ), mock.patch.object(
        sys,
        'argv',
        ['edg-run-test', '-r', '-o', str(self.run), str(outside)]
      ), mock.patch.dict(os.environ, {'EDG_TEST_HOME': str(self.home)}):
        self.write(self.home / '.edgy/config.json', b'{}')
        tool['main']()

    self.assertEqual(len(staging_paths), 1)
    self.assertFalse(staging_paths[0].exists())
    self.assertFalse(self.run.exists())
    self.assertEqual(
      (self.fs.get_recordings_dir(outside) / 'default.1.1.txt').read_bytes(),
      b'cmd\nshared\n'
    )

  def test_publication_uses_final_parent_and_preserves_unchanged_files(self):
    root = self.baseline('default.1.1.txt')
    parent = self.baseline('parent.1.1.txt')
    child = self.baseline('child.1.1.txt')
    unknown = self.baseline('unknown.1.1.txt')
    malformed = self.baseline('child.notes.txt')
    staging_dir = self.prepare_recording_staging()
    self.write(staging_dir / child.name)
    self.write(staging_dir / parent.name, b'cmd\nnew parent\n')
    self.write(staging_dir / root.name)
    self.assertEqual(parent.read_bytes(), b'cmd\nshared\n')
    root_stat = root.stat()
    child_stat = child.stat()
    self._finalize_test_recordings()
    self.assertEqual(parent.read_bytes(), b'cmd\nnew parent\n')
    self.assertEqual(child.read_bytes(), b'cmd\nshared\n')
    for path, before in [(root, root_stat), (child, child_stat)]:
      self.assertEqual(path.stat().st_mtime_ns, before.st_mtime_ns)
      self.assertEqual(path.stat().st_ctime_ns, before.st_ctime_ns)
      self.assertEqual(path.stat().st_ino, before.st_ino)
    self.assertTrue(unknown.exists())
    self.assertTrue(malformed.exists())
    self.assertFalse(staging_dir.exists())

  def test_overlay_deduplicates_unselected_configs_and_match_reports(self):
    self.baseline('default.1.1.txt')
    unselected = self.baseline('child.1.1.txt', b'cmd\nnew\n')
    self.baseline('default.1.matches.txt', b'matches\n')
    report = self.baseline('child.1.matches.txt', b'matches\n')
    staging_dir = self.prepare_recording_staging()
    self.write(staging_dir / 'parent.1.1.txt', b'cmd\nnew\n')
    self.write(staging_dir / 'parent.1.matches.txt', b'matches\n')
    self._finalize_test_recordings()
    self.assertFalse(unselected.exists())
    self.assertFalse(report.exists())
    self.assertFalse((report.parent / 'parent.1.matches.txt').exists())

  def test_command_header_is_part_of_equality(self):
    self.baseline('default.1.1.txt')
    staging_dir = self.prepare_recording_staging()
    self.write(staging_dir / 'child.1.1.txt', b'other command\nshared\n')
    self._finalize_test_recordings()
    path = self.fs.get_recording_path(self.test, 'child', 1, 1)
    self.assertTrue(path.exists())

  def test_empty_group_does_not_create_recording_directory(self):
    staging_dir = self.prepare_recording_staging()
    self._finalize_test_recordings()
    self.assertFalse(self.fs.get_recordings_dir(self.test).exists())
    self.assertFalse(staging_dir.exists())

  def test_publication_error_retains_staging_and_existing_recording(self):
    old = self.baseline('default.1.1.txt')
    staging_dir = self.prepare_recording_staging()
    self.write(staging_dir / old.name, b'cmd\nnew\n')
    with mock.patch('os.replace', side_effect = OSError('disk full')):
      with self.assertRaisesRegex(OSError, 'disk full'):
        self._finalize_test_recordings()
    self.assertEqual(old.read_bytes(), b'cmd\nshared\n')
    self.assertTrue(staging_dir.exists())
    self.assertEqual(list(old.parent.glob('.recording-*')), [])

  def test_graceful_cancel_waits_for_publication_thread(self):
    staging_dir = self.prepare_recording_staging()
    self.write(staging_dir / 'default.1.1.txt')
    started = threading.Event()
    finish = threading.Event()
    publish = self._finalize_test_recordings

    def delayed_publish(*args):
      started.set()
      if not finish.wait(2):
        raise AssertionError('publication was not released')
      publish()

    async def run():
      with mock.patch(
        'edgtest.exec._finalize_test_recordings',
        delayed_publish
      ):
        task = asyncio.create_task(
          finalize_test_recordings(self.fs, self.test, staging_dir)
        )
        while not started.is_set():
          await asyncio.sleep(0)
        task.cancel()
        await asyncio.sleep(0)
        task.cancel()
        await asyncio.sleep(0)
        self.assertFalse(task.done())
        finish.set()
        with self.assertRaises(asyncio.CancelledError):
          await task
      recording = self.fs.get_recording_path(self.test, DEFAULT, 1, 1)
      self.assertTrue(recording.exists())
      self.assertFalse(staging_dir.exists())

    asyncio.run(run())


class RecordingRunnerTests(RecordingFixture):
  # These tests exercise discovery and scheduling with controlled executions,
  # independently of the compiler. The Docker smoke test covers real output.
  def make_runner(self, loop, **overrides):
    self.tool = load_tool('edgy')
    args = dict(
      record_mode = True,
      randomize_test_order = False,
      pick_count = 0,
      job_count = 2,
      timeout_seconds = 0,
      max_fail_count = 0,
      disable_faster_mode = False,
      filters = '',
      replay = '',
      avoid_crashes = False,
      exclude_flakey_tests = False,
      run_slow_tests = False,
      regress_mode = False,
      debug_failures = False,
      show_commands = False,
      verbose = False,
    )
    args.update(overrides)
    runner = self.tool['DynamicLoadingTestRunner'](
      loop,
      SimpleNamespace(**args),
      [],
      [],
      multi_config_run = True
    )
    return runner

  def is_recorded(self, test):
    shared = test.file_system_test
    return shared.pending == 0 and shared.recording_staging is None

  def make_suites(self):
    suites = []
    for config in [DEFAULT, 'parent', 'child']:
      exp = self.tool['TestSuiteExpectations'](
        self.home / 'expectations' / config / 's.log',
        {}
      )
      suite = self.tool['TestSuiteConfig'](
        SimpleNamespace(name = config),
        's',
        self.test.parent,
        {'EDG_CONFIG': config},
        exp,
        set()
      )
      suite.set_current_run(self.tool['TestSuiteRun'](self.run, suite))
      suites.append(suite)
    return suites

  async def drive(self, runner, suites, execute):
    with mock.patch.dict(
      self.tool,
      record_test = execute,
      is_daemon_socket_alive = lambda: False
    ):
      with contextlib.redirect_stdout(io.StringIO()), \
           contextlib.redirect_stderr(io.StringIO()):
        # The common worker loop must wait when discovery has not queued any
        # work yet, rather than interpreting the empty queue as completion.
        running = asyncio.create_task(runner.run_tests(self.fs))
        await asyncio.sleep(0)
        _, code = await asyncio.gather(
          runner.load_tests(suites),
          running
        )
    return code

  def test_streams_test_instances_and_releases_staging(self):
    async def run():
      runner = self.make_runner(asyncio.get_running_loop())
      suites = self.make_suites()
      for index in range(12):
        self.write(self.test.with_name(f"t{index}.sft.cpp"), b'')
      seen = []
      staging_paths = {}
      started_while_loading = []

      async def execute(test_fs, reporter, test, *,
                        faster_mode, recording_dir):
        started_while_loading.append(not runner.all_tests_loaded.is_set())
        self.assertEqual(
          len([t for t in runner.tests if t.path == test.path]),
          3
        )
        staging_dir = test.file_system_test.recording_staging
        self.assertEqual(recording_dir, staging_dir)
        self.assertTrue(staging_dir.is_dir())
        self.assertNotIn(self.run, staging_dir.parents)
        self.assertEqual(
          staging_paths.setdefault(test.path, staging_dir),
          staging_dir
        )
        self.write(
          recording_dir / self.fs.get_output_filename(
            test.suite.run_config.name,
            1,
            1
          )
        )
        seen.append(test.path)
        await asyncio.sleep(.001)
        test.completed = True

      self.assertEqual(await self.drive(runner, suites, execute), 0)
      self.assertTrue(any(started_while_loading))
      self.assertEqual(len(seen), 36)
      self.assertEqual(len(set(staging_paths.values())), 12)
      self.assertTrue(
        all(not path.exists() for path in staging_paths.values())
      )
      self.assertTrue(
        all(self.is_recorded(test) for test in runner.tests)
      )
      for path in set(seen):
        self.assertEqual(
          [p.name for p in self.fs.get_recordings_dir(path).iterdir()],
          ['default.1.1.txt']
        )

    asyncio.run(run())

  def test_default_suffixes_and_per_configuration_filters(self):
    async def run(record_mode):
      runner = self.make_runner(
        asyncio.get_running_loop(),
        record_mode = record_mode
      )
      suites = self.make_suites()
      suites[0].env_override['RUN_TEST_SUFFIXES'] = 'sft.c'
      suites[1].env_override['RUN_TEST_SUFFIXES'] = 'custom'
      self.write(self.test, b'')
      self.write(self.test.with_name('c.sft.c'), b'')
      self.write(self.test.with_name('_slow.sft.cpp'), b'')
      self.write(self.test.with_name('ignored.custom'), b'')
      with mock.patch.object(
        runner,
        'get_suite_filters',
        side_effect = lambda suite: [lambda test: suite is not suites[1]]
      ):
        await runner.load_tests(suites)
      self.assertEqual(
        {(t.name, t.suite.run_config.name) for t in runner.tests},
        {(name, config) for name in ['c.sft.c', 't.sft.cpp']
         for config in [DEFAULT, 'child']}
      )
      self.assertEqual(len(runner.skipped_tests), 5)
      for test in runner.tests:
        copies = [t for t in runner.tests if t.path == test.path]
        if record_mode:
          self.assertEqual(test.file_system_test.pending, len(copies))
          self.assertIsNone(test.file_system_test.recording_staging)
        else:
          self.assertFalse(hasattr(test.file_system_test, 'pending'))
        self.assertFalse(hasattr(test.file_system_test, '__dict__'))
        self.assertTrue(
          all(t.file_system_test is test.file_system_test for t in copies)
        )

    for record_mode in [False, True]:
      with self.subTest(record_mode = record_mode):
        asyncio.run(run(record_mode))

  def test_suite_mapping_discovers_once_and_queues_configurations(self):
    async def run(record_mode):
      runner = self.make_runner(
        asyncio.get_running_loop(),
        record_mode = record_mode
      )
      suites = self.make_suites()
      others = self.make_suites()
      for suite in others:
        suite.name = 'other'
        suite.path = self.home / 'tests/other'
      self.write(self.test, b'')
      other_test = self.write(others[0].path / 't.sft.cpp', b'')
      test_suites = [
        instance for pair in zip(suites, others) for instance in pair
      ]
      with mock.patch(
        'edgtest.walk_test_directory',
        wraps = edgtest.walk_test_directory
      ) as walk:
        loading = asyncio.create_task(runner.load_tests(test_suites))
        try:
          await asyncio.sleep(0)
          # Every configuration is queued before the loader first yields.
          self.assertEqual(len(runner.test_queue), 3)
          self.assertEqual({t.path for t in runner.test_queue}, {self.test})
          shared = runner.test_queue[0].file_system_test
          self.assertTrue(
            all(test.file_system_test is shared for test in runner.test_queue)
          )
          if record_mode:
            self.assertEqual(shared.pending, 3)
          else:
            self.assertFalse(hasattr(shared, 'pending'))
        finally:
          await loading
        self.assertEqual(walk.call_count, 2)
      self.assertEqual(
        [t.path for t in runner.test_queue],
        [self.test] * 3 + [other_test] * 3
      )

    for record_mode in [False, True]:
      with self.subTest(record_mode = record_mode):
        asyncio.run(run(record_mode))

  def test_recording_rejects_randomization_and_sampling(self):
    for options in [dict(randomize_test_order = True), dict(pick_count = 4)]:
      with self.subTest(options = options):
        runner = self.make_runner(None, **options)
        with contextlib.redirect_stderr(io.StringIO()):
          with self.assertRaises(SystemExit) as raised:
            self.tool['validate_args'](runner.args)
        self.assertEqual(raised.exception.code, 2)
        runner.args.record_mode = False
        self.tool['validate_args'](runner.args)

  def test_comparison_still_randomizes_and_samples_pairs(self):
    async def run(pick_count):
      runner = self.make_runner(
        asyncio.get_running_loop(),
        record_mode = False,
        randomize_test_order = True,
        pick_count = pick_count
      )
      suites = self.make_suites()
      for index in range(5):
        self.write(self.test.with_name(f"t{index}.sft.cpp"), b'')
      seen = []

      async def execute(test_fs, reporter, test, *, faster_mode):
        self.assertTrue(runner.all_tests_loaded.is_set())
        seen.append((test.path, test.suite.run_config.name))
        test.completed = True

      with mock.patch.dict(
        self.tool,
        run_test = execute,
        is_daemon_socket_alive = lambda: False
      ):
        with contextlib.redirect_stdout(io.StringIO()):
          _, code = await asyncio.gather(
            runner.load_tests(suites),
            runner.run_tests(self.fs)
          )
      self.assertEqual(code, 0)
      self.assertEqual(len(seen), pick_count if pick_count != 0 else 15)
      self.assertEqual(len(seen), len(set(seen)))

    for pick_count in [0, 4]:
      with self.subTest(pick_count = pick_count):
        asyncio.run(run(pick_count))

  def test_timeout_cleans_unfinished_staging(self):
    async def run():
      runner = self.make_runner(
        asyncio.get_running_loop(),
        timeout_seconds = .01
      )
      suites = self.make_suites()
      self.write(self.test, b'')
      old = self.baseline('default.1.1.txt')

      async def execute(test_fs, reporter, test, *,
                        faster_mode, recording_dir):
        self.write(recording_dir / 'parent.1.1.txt', b'cmd\nnew\n')
        if test.suite is suites[0]:
          await asyncio.sleep(10)
        test.completed = True

      with contextlib.redirect_stdout(io.StringIO()):
        self.assertNotEqual(await self.drive(runner, suites, execute), 0)
      self.assertEqual(old.read_bytes(), b'cmd\nshared\n')
      self.assertFalse((old.parent / 'parent.1.1.txt').exists())
      self.assertFalse(
        any(self.is_recorded(test) for test in runner.tests)
      )
      staging_paths = [
        test.file_system_test.recording_staging for test in runner.tests
        if test.file_system_test.recording_staging is not None
      ]
      self.assertNotEqual(len(staging_paths), 0)
      self.assertTrue(all(not path.exists() for path in staging_paths))

    asyncio.run(run())

  def test_unpublished_results_preserve_expectations(self):
    async def run():
      runner = self.make_runner(asyncio.get_running_loop())
      suite = self.make_suites()[0]
      old_line = 't.sft.cpp:fp::FAIL:'
      suite.expectations._test_keyed_expectations = {'t.sft.cpp': [old_line]}
      shared = self.tool['RecordingTestFileSystemTest'](self.test)
      shared.pending = 1
      test = self.tool['TestSuiteTest'](suite, shared)
      test.completed = True
      report = self.tool['TestSuiteReport']()
      report.tests.append(test)
      suite.expectations.file_path.parent.mkdir(parents = True)
      self.tool['_record_expectations'](
        [(suite, report, self.run / 's.log')]
      )
      self.assertEqual(
        suite.expectations.file_path.read_text(),
        old_line + '\n'
      )
      shared.pending = 0
      shared.recording_staging = self.home / 'unfinished-staging'
      shared.recording_staging.mkdir()
      self.tool['_record_expectations'](
        [(suite, report, self.run / 's.log')]
      )
      self.assertEqual(
        suite.expectations.file_path.read_text(),
        old_line + '\n'
      )
      shutil.rmtree(shared.recording_staging)
      shared.recording_staging = None
      self.tool['_record_expectations'](
        [(suite, report, self.run / 's.log')]
      )
      self.assertEqual(suite.expectations.file_path.read_text(), '')

    asyncio.run(run())

  def test_interruption_keeps_finished_groups_and_cleans_active_staging(self):
    async def run():
      runner = self.make_runner(asyncio.get_running_loop(), job_count = 1)
      suites = self.make_suites()
      first = self.test.with_name('first.sft.cpp')
      second = self.test.with_name('second.sft.cpp')
      self.write(first, b'')
      self.write(second, b'')
      staged = asyncio.Event()

      async def execute(test_fs, reporter, test, *,
                        faster_mode, recording_dir):
        self.write(
          recording_dir / self.fs.get_output_filename(
            test.suite.run_config.name,
            1,
            1
          )
        )
        if test.path == second:
          staged.set()
          await asyncio.sleep(10)
        test.completed = True

      # Control admission order while still using the real streaming loader.
      with mock.patch(
        'edgtest.walk_test_directory',
        return_value = iter([first])
      ):
        await runner.load_tests(suites)
      shared = self.tool['RecordingTestFileSystemTest'](second)
      second_instances = [
        self.tool['TestSuiteTest'](suite, shared) for suite in suites
      ]
      runner.tests.extend(second_instances)
      runner.test_queue[0:0] = second_instances
      shared.pending = len(second_instances)
      with mock.patch.dict(
        self.tool,
        record_test = execute,
        is_daemon_socket_alive = lambda: False
      ):
        running = asyncio.create_task(runner.run_tests(self.fs))
        await asyncio.wait_for(staged.wait(), timeout = 2)
        running.cancel()
        self.assertNotEqual(await running, 0)
      self.assertTrue(
        all(self.is_recorded(test) for test in runner.tests[:3])
      )
      self.assertFalse(
        any(self.is_recorded(test) for test in second_instances)
      )
      self.assertTrue(self.fs.get_recordings_dir(first).is_dir())
      self.assertFalse(self.fs.get_recordings_dir(second).exists())
      staging_paths = [
        test.file_system_test.recording_staging for test in runner.tests
        if test.file_system_test.recording_staging is not None
      ]
      self.assertNotEqual(len(staging_paths), 0)
      self.assertTrue(all(not path.exists() for path in staging_paths))

    with contextlib.redirect_stdout(io.StringIO()):
      asyncio.run(run())

  def test_published_source_preserves_skipped_configuration_expectations(self):
    self.make_runner(None)
    suite = self.make_suites()[0]
    old_line = 't.sft.cpp:fp::FAIL:'
    suite.expectations._test_keyed_expectations = {'t.sft.cpp': [old_line]}
    shared = self.tool['RecordingTestFileSystemTest'](self.test)
    self._finalize_test_recordings()
    skipped = self.tool['TestSuiteTest'](suite, shared)
    report = self.tool['TestSuiteReport']()
    report.skipped_tests.append(skipped)
    suite.expectations.file_path.parent.mkdir(parents = True)
    self.tool['_record_expectations'](
      [(suite, report, self.run / 's.log')]
    )
    self.assertEqual(
      suite.expectations.file_path.read_text(),
      old_line + '\n'
    )

  def test_finalization_failure_fails_run_and_cleans_staging(self):
    async def run():
      runner = self.make_runner(asyncio.get_running_loop())
      suites = self.make_suites()
      self.write(self.test, b'')

      async def execute(test_fs, reporter, test, *,
                        faster_mode, recording_dir):
        self.write(
          recording_dir / self.fs.get_output_filename(
            test.suite.run_config.name,
            1,
            1
          )
        )
        test.completed = True

      with mock.patch('os.replace', side_effect = OSError('disk full')):
        self.assertNotEqual(await self.drive(runner, suites, execute), 0)
      self.assertFalse(
        any(self.is_recorded(test) for test in runner.tests)
      )
      staging = runner.tests[0].file_system_test.recording_staging
      self.assertIsNotNone(staging)
      self.assertFalse(staging.exists())

    with contextlib.redirect_stdout(io.StringIO()):
      with contextlib.redirect_stderr(io.StringIO()):
        asyncio.run(run())

  def test_execution_exception_cleans_staging_and_fails_run(self):
    async def run():
      runner = self.make_runner(asyncio.get_running_loop())
      suites = self.make_suites()
      self.write(self.test, b'')
      old = self.baseline('default.1.1.txt')

      async def execute(test_fs, reporter, test, *,
                        faster_mode, recording_dir):
        self.write(recording_dir / 'default.1.1.txt', b'partial')
        raise RuntimeError('execution failed')

      self.assertNotEqual(await self.drive(runner, suites, execute), 0)
      self.assertEqual(old.read_bytes(), b'cmd\nshared\n')
      staging_paths = [
        test.file_system_test.recording_staging for test in runner.tests
        if test.file_system_test.recording_staging is not None
      ]
      self.assertNotEqual(len(staging_paths), 0)
      self.assertTrue(all(not path.exists() for path in staging_paths))

    with contextlib.redirect_stdout(io.StringIO()):
      asyncio.run(run())

  def test_process_signal_cleans_incomplete_staging(self):
    program = textwrap.dedent('''
      import asyncio
      import os
      import signal
      from unittest import mock
      import edgtest
      import edgutil
      from test_edgtest_recording import RecordingRunnerTests

      fixture = RecordingRunnerTests()
      fixture.setUp()
      try:
        loop = edgutil.lazy_init_event_loop()
        runner = fixture.make_runner(loop)
        suites = fixture.make_suites()
        fixture.write(fixture.test, b'')
        old = fixture.baseline('default.1.1.txt')

        async def execute(test_fs, reporter, test, *,
                        faster_mode, recording_dir):
          fixture.write(recording_dir / 'default.1.1.txt', b'partial')
          loop.call_soon(os.kill, os.getpid(), signal.SIGINT)
          await asyncio.sleep(10)

        with mock.patch.dict(
          fixture.tool,
          record_test = execute,
          is_daemon_socket_alive = lambda: False
        ):
          code, tests, skipped = fixture.tool['supervise_testing'](
            runner.args, fixture.fs, suites, multi_config_run = True
          )
        assert code != 0
        assert old.read_bytes() == b'cmd\\nshared\\n'
        assert any(
          test.file_system_test.recording_staging is not None
          for test in tests
        )
        for test in tests:
          staging = test.file_system_test.recording_staging
          if staging is not None:
            assert not staging.exists()
      finally:
        fixture.doCleanups()
    ''')
    env = os.environ.copy()
    env['PYTHONPATH'] = os.pathsep.join([
      str(Path(__file__).resolve().parents[1] / 'pylibs'),
      str(Path(__file__).resolve().parent),
    ])
    result = subprocess.run(
      [sys.executable, '-c', program],
      env = env,
      capture_output = True,
      text = True,
      timeout = 10
    )
    self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
