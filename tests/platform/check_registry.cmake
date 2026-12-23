# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

# Check that the cases listed by the host_envir test driver (--list) are
# exactly the cases registered with CTest in CMakeLists.txt.
#
# Usage: cmake -DDRIVER=<host_envir_test> -DCASES=<case,...>
#              -P check_registry.cmake

cmake_minimum_required(VERSION 3.19)

if(NOT DEFINED DRIVER OR NOT DEFINED CASES)
  message(FATAL_ERROR "DRIVER and CASES must be defined")
endif()
string(REPLACE "," ";" CASES "${CASES}")

execute_process(COMMAND "${DRIVER}" --list
                OUTPUT_VARIABLE listed
                RESULT_VARIABLE result)
if(NOT result EQUAL 0)
  message(FATAL_ERROR "\"${DRIVER} --list\" failed: ${result}")
endif()
string(REPLACE "\r" "" listed "${listed}")
string(STRIP "${listed}" listed)
string(REPLACE "\n" ";" listed "${listed}")

set(problems "")
foreach(case IN LISTS listed)
  if(NOT case IN_LIST CASES)
    string(APPEND problems
           "  ${case}: in the driver but not in HOST_ENVIR_CASES\n")
  endif()
endforeach()
foreach(case IN LISTS CASES)
  if(NOT case IN_LIST listed)
    string(APPEND problems
           "  ${case}: in HOST_ENVIR_CASES but not in the driver\n")
  endif()
endforeach()
if(NOT problems STREQUAL "")
  message(FATAL_ERROR "host_envir test registry out of sync:\n${problems}")
endif()
