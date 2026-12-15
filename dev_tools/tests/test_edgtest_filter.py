# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

'''Tests for normalization of runtime-library linker diagnostics.'''

import unittest

from pathlib import Path
from unittest.mock import patch

from edgtest.filter import BuildConstants, Normalizer

REPO_DIR = Path(__file__).resolve().parents[2]


class RuntimeDiagnosticNormalizationTests(unittest.TestCase):
  def setUp(self) -> None:
    docker_check = patch(
      'edgtest.filter.edgdocker.is_running_in_docker',
      return_value = False
    )
    docker_check.start()
    self.addCleanup(docker_check.stop)
    self.normalizer = self.make_normalizer()

  def make_normalizer(self) -> Normalizer:
    return Normalizer(
      normalize_il = False,
      env = {
        'TMPDIR': '/test-tmp',
        'RUN_TEST_CURR_DIR': str(REPO_DIR / 'tests/tests/regressions'),
      },
      build_constants = BuildConstants(
        '1.0',
        'test',
        '',
        frozenset(),
        frozenset()
      )
    )

  def test_ci_and_local_runtime_diagnostics_match(self) -> None:
    diagnostic = (
      "{source}:37: multiple definition of `std::exception::exception()'; "
      'Test_name.o:Test_name.int.c:(.text+0xXX): first defined here\n'
    )
    expected = diagnostic.format(
      source = '/edg/workspace/lib_src/exception.c'
    )
    for source in (
      f"{REPO_DIR}/lib_src/exception.c",
      'build/lib_src/edg-cpp-rt-cache/./lib_src/exception.c',
      'build/lib_src/edg-cpp-rt-cache/lib_src/exception.c',
      'build/lib_src/edg-cpp-rt-linux_x86_64-cache/./lib_src/exception.c',
    ):
      with self.subTest(source = source):
        self.assertEqual(
          self.normalizer.process_line(diagnostic.format(source = source)),
          expected
        )

  def test_archive_member_and_diagnostic_details_are_preserved(self) -> None:
    line = (
      '/usr/sbin/ld: /edg/workspace/build/gcc-windows-like/lib/'
      'libedgrt.a(throw.o):build/lib_src/edg-cpp-rt-cache/./lib_src/'
      "throw.c:209: multiple definition of `type identifier for "
      "std::nullptr_t'; Test_name.o:(.bss+0xb): first defined here\n"
    )
    self.assertEqual(
      self.normalizer.process_line(line),
      line.replace(
        'build/lib_src/edg-cpp-rt-cache/./lib_src/',
        '/edg/workspace/lib_src/'
      )
    )

  def test_unrelated_paths_are_preserved(self) -> None:
    for path in (
      'build/lib_src/another-cache/./lib_src/throw.c:209:',
      'build/lib_src/edg-cpp-rt-cache/./other/throw.c:209:',
      '/somewhere/build/lib_src/edg-cpp-rt-cache/./lib_src/throw.c:209:',
      'build/lib_src/edg-cpp-rt-cache/./lib_src/throw.c',
      'build/lib_src/edg-cpp-rt-cache/./lib_src/throw.cpp:209:',
    ):
      with self.subTest(path = path):
        self.assertEqual(self.normalizer.process_line(path), path)

  def test_runtime_paths_are_unchanged_in_docker_dev_env(self) -> None:
    line = 'build/lib_src/edg-cpp-rt-cache/./lib_src/exception.c:37:\n'
    canonical = '/edg/workspace/lib_src/exception.c:37:\n'
    for in_docker, checkout, expected in (
      (False, REPO_DIR, canonical),
      (False, Path('/edg/workspace'), canonical),
      (True, Path('/__w/compiler/compiler'), canonical),
      (True, Path('/edg/workspace'), line),
    ):
      with self.subTest(in_docker = in_docker, checkout = checkout):
        with patch(
          'edgtest.filter.edgdocker.is_running_in_docker',
          return_value = in_docker
        ), patch(
          'edgtest.filter.edgutil.try_find_mono_repo',
          return_value = checkout
        ):
          normalizer = self.make_normalizer()
        self.assertEqual(normalizer.process_line(line), expected)
        self.assertEqual(
          normalizer.process_line('symbol __T12345678\n'),
          'symbol __TXXXXXXXXX\n'
        )
