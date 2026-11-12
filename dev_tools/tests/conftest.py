# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

import pytest


def pytest_addoption(parser: pytest.Parser) -> None:
  parser.addoption(
    '--update-rematerialize',
    action = 'store_true',
    help = 'rewrite rematerialization expected.txt files for review'
  )
