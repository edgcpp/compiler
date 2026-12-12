# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

# Create an empty scratch directory for each host_envir test case.
#
# Usage: cmake -DSCRATCH_ROOT=<dir> -DCASES=<case,...>
#              -P make_scratch_dirs.cmake

cmake_minimum_required(VERSION 3.19)

if(NOT DEFINED SCRATCH_ROOT OR NOT DEFINED CASES)
  message(FATAL_ERROR "SCRATCH_ROOT and CASES must be defined")
endif()
string(REPLACE "," ";" CASES "${CASES}")

file(REMOVE_RECURSE "${SCRATCH_ROOT}")
foreach(case IN LISTS CASES)
  # Each case's TMPDIR/TMP points at its "tmp" subdirectory.
  file(MAKE_DIRECTORY "${SCRATCH_ROOT}/${case}/tmp")
endforeach()
