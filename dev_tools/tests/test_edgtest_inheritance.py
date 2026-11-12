# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Configuration chains and cleanup when adopting a new parent.'''

import ast
import asyncio
import contextlib
import io
import importlib.util
import difflib
import shutil
import json
import os
import subprocess
import sys
import textwrap
import tempfile
import unittest

from pathlib import Path
from unittest import mock

from edgtest import TestFileSystem, expectations, runtest
from edgtest.exec import finalize_test_recordings

DEFAULT = 'edg_x86_64'
ROOT = Path(__file__).resolve().parents[2]


def configuration(parents=None):
  return {
    'default_config': DEFAULT,
    'config': {'c': {'variants': [{'name': name} for name in
                                  [DEFAULT, 'parent', 'child', 'sibling']]}},
    'inheritance': parents or {}
  }


def filesystem(data = None, home = ROOT / 'tests'):
  return TestFileSystem(
    home,
    config = configuration({'child': 'parent'}) if data is None else data
  )


def load_tool(name):
  # Import CLI definitions without launching the CLI or changing ASLR.
  path = ROOT / 'dev_tools' / 'bin' / name
  tree = ast.parse(path.read_text())
  tree.body = [node for node in tree.body if not (
    isinstance(node, ast.Expr) and isinstance(node.value, ast.Call) and
    isinstance(node.value.func, ast.Name) and node.value.func.id in
    {'main', 'ensure_launched_with_alsr_disabled'}
  )]
  namespace = {'__name__': name, '__file__': str(path)}
  exec(compile(tree, str(path), 'exec'), namespace)
  return namespace


class ChainTests(unittest.TestCase):
  def test_config_chain_results_are_independent(self):
    test_fs = filesystem()
    config_chain = test_fs.get_config_chain('child')
    config_chain.clear()
    cached_chain = test_fs.get_config_chain('child')
    self.assertEqual(cached_chain, ['child', 'parent', DEFAULT])
    cached_chain.append('sibling')
    self.assertEqual(
      test_fs.get_config_chain('child'),
      ['child', 'parent', DEFAULT]
    )
    other_fs = filesystem(configuration({'child': 'sibling'}))
    self.assertEqual(
      other_fs.get_config_chain('child'),
      ['child', 'sibling', DEFAULT]
    )

  def test_legacy_and_transitive_candidates(self):
    self.assertEqual(
      filesystem(configuration()).get_config_chain('child'),
      ['child', DEFAULT]
    )
    test_fs = filesystem()
    self.assertEqual(
      test_fs.get_config_chain('child'),
      ['child', 'parent', DEFAULT]
    )
    self.assertEqual(
      test_fs.get_recording_possible_names('child', 2, 3),
      ['child.2.3.txt', 'parent.2.3.txt', 'default.2.3.txt']
    )
    self.assertEqual(
      test_fs.get_matches_possible_names('child', 2),
      [
        'child.2.matches.txt',
        'parent.2.matches.txt',
        'default.2.matches.txt',
      ]
    )

  def test_invalid_relationships(self):
    for parents in [
      [],
      {'child': None},
      {'child': 'unknown'},
      {'unknown': 'parent'},
      {'child': 'child'},
      {'child': 'parent', 'parent': 'child'},
      {'child': 'parent', 'parent': 'sibling', 'sibling': 'parent'},
      {DEFAULT: 'child', 'child': DEFAULT},
    ]:
      with self.subTest(parents = parents), self.assertRaises(ValueError):
        data = configuration()
        data['inheritance'] = parents
        filesystem(data)

  def test_default_must_name_a_configured_variant(self):
    for default in [None, '', 'unknown', 1, []]:
      with self.subTest(default = default), self.assertRaises(ValueError):
        data = configuration()
        data['default_config'] = default
        filesystem(data)
    data = configuration()
    del data['default_config']
    with self.assertRaises(ValueError):
      filesystem(data)

  def test_default_cannot_have_a_parent(self):
    for default in [DEFAULT, 'parent']:
      with self.subTest(default = default):
        data = configuration({default: 'child'})
        data['default_config'] = default
        with self.assertRaisesRegex(
          ValueError,
          f"Default configuration {default} cannot have a parent"
        ):
          filesystem(data)

  def test_default_is_configured_root(self):
    data = configuration({'child': 'parent'})
    data['default_config'] = 'parent'
    test_fs = filesystem(data)
    self.assertEqual(test_fs.default_config, 'parent')
    self.assertEqual(test_fs.get_config_chain('parent'), ['parent'])
    self.assertEqual(
      test_fs.get_recording_possible_names('parent', 1, 2),
      ['default.1.2.txt']
    )
    self.assertEqual(
      test_fs.get_output_filename('parent', 1, 2),
      'default.1.2.txt'
    )
    self.assertEqual(
      test_fs.get_matches_filename('parent', 1),
      'default.1.matches.txt'
    )
    self.assertEqual(
      test_fs.get_output_filename(DEFAULT, 1, 2),
      f"{DEFAULT}.1.2.txt"
    )
    self.assertEqual(
      test_fs.get_config_chain('child'),
      ['child', 'parent']
    )


class FileTests(unittest.TestCase):
  def setUp(self):
    temp = tempfile.TemporaryDirectory()
    self.addCleanup(temp.cleanup)
    self.home = Path(temp.name)
    self.test_fs = filesystem(home = self.home)

  def write(self, path, content):
    dest = self.home / path
    dest.parent.mkdir(parents = True, exist_ok = True)
    dest.write_bytes(content)
    return dest

  def finalize_recordings(self):
    with tempfile.TemporaryDirectory() as staging_dir:
      asyncio.run(
        finalize_test_recordings(
          self.test_fs,
          Path('t.sft.cpp'),
          Path(staging_dir)
        )
      )

  def test_loads_configuration_once_and_resolves_test_paths(self):
    config_path = self.write(
      '.edgy/config.json',
      json.dumps(configuration({'child': 'parent'})).encode()
    )
    test_fs = TestFileSystem(self.home)
    config_path.write_text('invalid config after construction')
    recording = self.write(
      'tests/s/.t.rto/parent.1.2.txt',
      b'cmd\nbody\n'
    )
    relative_test = Path('s/t.sft.cpp')
    absolute_test = test_fs.tests_dir / relative_test
    for test in [relative_test, absolute_test]:
      self.assertEqual(test_fs.find_recording(test, 'child', 1, 2), recording)
      self.assertEqual(
        test_fs.get_recording_path(test, 'child', 1, 2),
        recording.with_name('child.1.2.txt')
      )
      self.assertEqual(
        test_fs.get_matches_path(test, DEFAULT, 1),
        recording.with_name('default.1.matches.txt')
      )
    self.assertIsNone(test_fs.find_recording(relative_test, 'sibling', 1, 2))
    self.assertIsNone(test_fs.find_matches(relative_test, 'child', 1))

  def test_patched_expectations_use_the_same_chain(self):
    test_fs = self.test_fs
    self.write(f"expectations/{DEFAULT}/s.log", b't:fp::FAIL:\n')
    patched_dir = self.home / 'patched-expectations'
    self.write(f"patched-expectations/{DEFAULT}/s.log", b't:fp::FAIL:\n')
    self.write('patched-expectations/parent/s.log', b't:fp::PASS:\n')
    self.write('patched-expectations/.edgy/config.json', b'invalid')
    paths = test_fs.get_expectation_paths('child', 's')
    self.assertEqual(
      [path.parent.name for path in paths],
      ['child', 'parent', DEFAULT]
    )
    tool = load_tool('edg-rematerialize-test-run')
    original = {}
    patched = {}
    tool['load_test_suite_expectations'](
      test_fs,
      original,
      's',
      'child',
      test_fs.expectations_dir
    )
    tool['load_test_suite_expectations'](
      test_fs,
      patched,
      's',
      'child',
      patched_dir
    )
    self.assertEqual(original, {'s/t': ['t:fp::FAIL:']})
    self.assertEqual(patched, {})

  @unittest.skipUnless(
    importlib.util.find_spec('websockets'),
    'reviewer dependencies are required'
  )
  def test_reviewer_keeps_inherited_recordings_confined(self):
    from edgacknowledg.client.shared import (
      IllegalFileAccessError,
      SandboxContext,
    )
    from edgacknowledg.client.test import _test_if_any_output_exists
    review_home = self.home / 'review'
    test_fs = filesystem(home = review_home)
    recording = self.write(
      'review/tests/.t.rto/parent.1.1.txt',
      b'cmd\nbody\n'
    )
    directory = SandboxContext(review_home).subpath(recording.parent)
    self.assertEqual(
      _test_if_any_output_exists(test_fs, directory, 'child', 1, 1).path,
      recording
    )
    secret = self.write('secret', b'outside the review')
    recording.unlink()
    recording.symlink_to(secret)
    with self.assertRaises(IllegalFileAccessError):
      _test_if_any_output_exists(test_fs, directory, 'child', 1, 1)

  def test_overlong_inherited_expectations_are_rejected(self):
    from edgutil import MAX_LINE_CHARS
    path = self.write(
      'expectations/parent/s.log',
      b'x' * (MAX_LINE_CHARS + 1)
    )
    tool = load_tool('edg-rematerialize-test-run')
    diagnostics = io.StringIO()
    with contextlib.redirect_stderr(diagnostics):
      with self.assertRaises(SystemExit) as raised:
        tool['load_test_suite_expectations'](
          self.test_fs,
          {},
          's',
          'child',
          self.test_fs.expectations_dir
        )
    self.assertEqual(raised.exception.code, 1)
    self.assertIn(str(path), diagnostics.getvalue())

  def test_cleanup_uses_first_ancestor_and_cleans_unselected_configs(self):
    directory = self.home / 'tests' / '.t.rto'
    for prefix, value in [('default', b'root'), ('parent', b'parent'),
                          ('child', b'root'), ('sibling', b'root'),
                          ('unknown', b'root')]:
      for suffix in ['1.1.txt', '1.matches.txt']:
        self.write(f"tests/.t.rto/{prefix}.{suffix}", value)
    self.finalize_recordings()
    self.assertTrue((directory / 'child.1.1.txt').exists())
    self.assertTrue((directory / 'unknown.1.1.txt').exists())
    self.assertFalse((directory / 'sibling.1.1.txt').exists())
    self.assertFalse((directory / 'sibling.1.matches.txt').exists())
    (directory / 'child.1.1.txt').write_bytes(b'parent')
    self.finalize_recordings()
    self.assertFalse((directory / 'child.1.1.txt').exists())
    chosen = self.test_fs.find_recording(Path('t.sft.cpp'), 'child', 1, 1)
    self.assertEqual(chosen.name, 'parent.1.1.txt')

  def test_overlay_missing_files_pass_and_delta_roundtrip(self):
    root = self.write('root.log', b't:fp::FAIL:\nu:fp::FAIL:\n')
    parent = self.write('parent.log', b't:fp::PASS:\nv:fp::FAIL:\n')
    child = self.write('child.log', b'v:fp::PASS:\n')
    paths = [child, self.home / 'missing.log', parent, root]
    self.assertEqual(expectations.load_effective_lines(paths), ['u:fp::FAIL:'])
    effective_parent = expectations.load_effective_lines([parent, root])
    effective_child = expectations.load_effective_lines(paths)
    delta = expectations.compute_expectation_delta(
      effective_parent,
      effective_child
    )
    self.assertEqual(
      expectations.overlay_expectations(effective_parent, delta),
      effective_child
    )

  def test_adopting_parent_needs_only_recording_deduplication(self):
    directory = self.home / 'tests' / '.t.rto'
    self.write('tests/.t.rto/default.1.1.txt', b'cmd\nold fallback\n')
    self.write('tests/.t.rto/parent.1.1.txt', b'cmd\nfamily output\n')
    self.write('tests/.t.rto/parent.1.matches.txt', b'family matches\n')
    self.write('tests/.t.rto/child.2.1.txt', b'cmd\nchild override\n')
    self.write('tests/.t.rto/parent.3.1.txt', b'cmd\nshared\n')
    redundant = self.write('tests/.t.rto/child.3.1.txt', b'cmd\nshared\n')
    before = {path.name for path in directory.iterdir()}
    self.finalize_recordings()
    after = {path.name for path in directory.iterdir()}
    self.assertEqual(after, before - {redundant.name})
    # No child file is synthesized to preserve the former default fallback.
    self.assertFalse((directory / 'child.1.1.txt').exists())
    self.assertFalse((directory / 'child.1.matches.txt').exists())
    inherited = self.test_fs.find_recording(Path('t.sft.cpp'), 'child', 1, 1)
    self.assertEqual(inherited.name, 'parent.1.1.txt')
    self.assertTrue((directory / 'child.2.1.txt').exists())
    self.finalize_recordings()
    self.assertEqual({path.name for path in directory.iterdir()}, after)

  def test_finalization_ignores_signals_and_restores_handlers(self):
    self.write('tests/s/.t.rto/default.1.1.txt', b'cmd\nshared\n')
    redundant = self.write('tests/s/.t.rto/parent.1.1.txt', b'cmd\nshared\n')
    program = textwrap.dedent('''
      import asyncio
      import os
      import signal
      import sys
      from pathlib import Path
      from types import SimpleNamespace
      from unittest import mock
      import edgutil
      from test_edgtest_inheritance import filesystem, load_tool

      async def prepare(loop):
        pass

      signals = (signal.SIGINT, signal.SIGTERM)
      previous = {signum: signal.getsignal(signum) for signum in signals}
      edgutil.run_asyncio_loop(prepare)
      assert {s: signal.getsignal(s) for s in signals} == previous
      home = Path(sys.argv[1])
      test_fs = filesystem(home = home)
      tool = load_tool('edgy')
      args = SimpleNamespace(record_mode = True, job_count = 1)
      tests = [SimpleNamespace(
        completed = True,
        killed = False,
        path = home / 'tests/s/t.sft.cpp'
      )]

      async def worker(function, *args):
        for signum in signals:
          os.kill(os.getpid(), signum)
          await asyncio.sleep(0)
        return function(*args)

      def generate_logs(*args):
        return ['logs written']

      with mock.patch.dict(tool, generate_logs = generate_logs):
        with mock.patch('edgutil.async_to_thread', worker):
          tool['finalize_test_run'](args, [], tests, [])
      assert {s: signal.getsignal(s) for s in signals} == previous
      assert (home / 'tests/s/.t.rto/parent.1.1.txt').exists()
      print('finalized')

      async def interrupt(loop):
        os.kill(os.getpid(), signal.SIGINT)
        await asyncio.sleep(1)

      try:
        edgutil.run_asyncio_loop(interrupt)
      except asyncio.CancelledError:
        print('interruptible again')
      else:
        raise AssertionError('The next run was not interruptible')
    ''')
    env = os.environ.copy()
    env['PYTHONPATH'] = os.pathsep.join([
      str(ROOT / 'dev_tools/pylibs'),
      str(ROOT / 'dev_tools/tests'),
    ])
    result = subprocess.run(
      [sys.executable, '-c', program, str(self.home)],
      env = env,
      capture_output = True,
      text = True,
      timeout = 10
    )
    self.assertEqual(result.returncode, 0, result.stderr)
    self.assertEqual(
      result.stdout.splitlines(),
      ['logs written', 'finalized', 'interruptible again']
    )
    self.assertTrue(redundant.exists())

  def test_finalization_does_not_deduplicate_outside_recording_mode(self):
    from types import SimpleNamespace
    tool = load_tool('edgy')
    args = SimpleNamespace(record_mode = False)
    logs = mock.Mock(return_value = [])

    async def background_worker(function, *args):
      self.assertIs(function, logs)
      return function(*args)

    output = io.StringIO()
    with mock.patch.dict(tool, generate_logs = logs):
      with mock.patch('edgutil.async_to_thread', background_worker):
        with mock.patch(
          'edgutil.run_asyncio_loop',
          side_effect = lambda consumer, **kwargs: asyncio.run(consumer(None))
        ):
          with contextlib.redirect_stdout(output):
            tool['finalize_test_run'](args, [], [], [])
    logs.assert_called_once_with(args, [], [], [])
    self.assertEqual(output.getvalue(), '')

  def test_adopting_parent_deduplicates_only_explicit_expectations(self):
    parent = ['shared:fp::FAIL:', 'new:fp::FAIL:', 'passing:fp::FAIL:']
    own = ['shared:fp::FAIL:', 'own:fp::FAIL:', 'passing:fp::PASS:']
    effective = expectations.overlay_expectations(parent, own)
    delta = expectations.compute_expectation_delta(parent, effective)
    self.assertEqual(set(delta), {'own:fp::FAIL:', 'passing:fp::PASS:'})
    self.assertIn('new:fp::FAIL:', effective)
    self.assertEqual(
      set(expectations.overlay_expectations(parent, delta)),
      set(effective)
    )

  def test_record_expectations_reloads_effective_parent_in_depth_order(self):
    tool = load_tool('edgy')
    from types import SimpleNamespace
    root = self.write(f"expectations/{DEFAULT}/s.log", b'a:fp::FAIL:\n')
    parent = self.write('expectations/parent/s.log', b'a:fp::PASS:\n')
    child = self.write('expectations/child/s.log', b'')
    root_log = self.write('run/root.log', b'a:fp::FAIL:\nb:fp::FAIL:\n')
    parent_log = self.write('run/parent.log', b'b:fp::FAIL:\n')
    child_log = self.write('run/child.log', b'b:fp::FAIL:\n')
    jobs = []
    for own, parents, log in [(child, [parent, root], child_log),
                              (parent, [root], parent_log),
                              (root, [], root_log)]:
      exp = SimpleNamespace(
        file_path = own,
        parent_file_paths = parents,
        parent_file_path = parents[0] if parents else None
      )
      jobs.append((SimpleNamespace(expectations = exp), None, log))
    tool['_record_expectations'](jobs)
    self.assertEqual(child.read_text(), '')
    self.assertEqual(
      expectations.load_effective_lines([child, parent, root]),
      ['b:fp::FAIL:']
    )

  def test_filesystem_selects_inherited_recordings(self):
    directory = self.home / 'tests' / '.t.rto'
    command = self.write('tests/.t.rto/parent.3.2.txt', b'cmd\nbody\n')
    matches = self.write('tests/.t.rto/parent.3.matches.txt', b'match\n')
    self.assertEqual(
      self.test_fs.find_recording(Path('t.sft.cpp'), 'child', 3, 2),
      command
    )
    self.assertEqual(
      self.test_fs.find_matches(Path('t.sft.cpp'), 'child', 3),
      matches
    )

  def test_rematerialization_counts_default_recordings(self):
    tool = load_tool('edg-rematerialize-test-run')
    directory = self.home / 'tests' / '.t.rto'
    self.write('tests/.t.rto/default.3.2.txt', b'cmd\ndefault\n')
    self.write('tests/.t.rto/parent.9.9.txt', b'cmd\nparent\n')
    self.write('tests/.t.rto/child.9.9.txt', b'cmd\nchild\n')
    self.assertEqual(tool['get_num_cases'](directory, ['default']), 3)
    self.assertEqual(tool['get_num_commands'](directory, 3, ['default']), 2)
    self.assertEqual(tool['get_num_commands'](directory, 9, ['default']), 0)

  @unittest.skipUnless(shutil.which('patch'), 'patch tool is required')
  def test_rematerialization_includes_descendants_of_changed_parent(self):
    tool = load_tool('edg-rematerialize-test-run')
    self.home = self.home / 'tests'
    self.write(
      '.edgy/config.json',
      json.dumps(configuration({'child': 'parent'})).encode()
    )
    test = self.write(
      'tests/s/probe.sft.cpp',
      b'//type:fp\nint main() {}\n'
    )
    self.write('tests/s/.probe.rto/default.1.1.txt', b'cmd\nroot\n')
    self.write('tests/s/.probe.rto/parent.1.1.txt', b'cmd\nold family\n')
    recording = 'tests/tests/s/.probe.rto/parent.1.1.txt'
    patch_text = ''.join(
      difflib.unified_diff(
        ['cmd\n', 'old family\n'],
        ['cmd\n', 'new family\n'],
        fromfile = 'a/' + recording,
        tofile = 'b/' + recording
      )
    )
    patch = self.write('recording.diff', patch_text.encode())
    diff = tool['DiffFileDescr'](recording, patch)
    test_fs = TestFileSystem(self.home)
    for config in test_fs.configs:
      (test_fs.expectations_dir / config).mkdir(parents = True)
    state = tool['collect_affected_tests'](test_fs, [diff])
    self.assertEqual(state.tests, {test})
    self.assertEqual(state.configs, {'parent'})
    patched = self.home / 'patched'
    patched.mkdir()
    run = self.home / 'run'
    run.mkdir()

    async def simulate():
      loop = asyncio.get_running_loop()
      self.assertTrue(
        await tool['materialize_tests'](
          loop,
          self.home,
          patched,
          [diff],
          state
        )
      )
      await tool['simulate_testing'](
        loop,
        test_fs,
        run,
        patched,
        [diff],
        state
      )

    async def inline_worker(function, *args, **kwargs):
      return function(*args, **kwargs)

    # Exercise archive generation without depending on executor scheduling.
    with mock.patch('edgutil.async_to_thread', inline_worker):
      asyncio.run(simulate())
    self.assertEqual(
      {path.name for path in run.iterdir()},
      {'parent', 'child'}
    )
    for name in ['parent', 'child']:
      self.assertIn(
        'OUTPUT MISMATCH',
        (run / name / 'changes.elog').read_text()
      )


if __name__ == '__main__':
  unittest.main()
