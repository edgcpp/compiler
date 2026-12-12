# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

# List of all historic files for the front end.
set(ALL_C_FILES "${CORE_FRONT_END_SOURCE_FILES}")

# Load the specified macro configuration for cpfe.
macro_configuration_to_compile_definitions("cpfe")

# compile .c files as C++
set_source_files_properties(${ALL_C_FILES} PROPERTIES LANGUAGE CXX)

# Build everything except the file containing main as an object library so
# that other executables (e.g., the platform tests in tests/platform) can link
# exactly the objects that make up cpfe.
set(MAIN_C_FILE "${PROJECT_SOURCE_DIR}/cfe.c")
set(OBJ_C_FILES "${ALL_C_FILES}")
list(REMOVE_ITEM OBJ_C_FILES "${MAIN_C_FILE}")
add_library(cpfe-objs OBJECT ${OBJ_C_FILES})
add_dependencies(cpfe-objs error-info)
add_softfloat_to_target(cpfe-objs)

# Set the name of the primary binary (i.e., the one that actually contains
# the front end source code).
set(primary_front_end_target "cpfe")

if($CACHE{MULTI_THREADED_DAEMON})
  # Add the daemon executable.
  add_executable(cpfe-daemon ${MAIN_C_FILE} ${TXT_FILES})
  target_link_libraries(cpfe-daemon cpfe-objs)

  # Additionally add the client executable.
  set(cli_src_file ${CMAKE_SOURCE_DIR}/util/cfe_daemon_client.c)
  set_source_files_properties(${cli_src_file} PROPERTIES LANGUAGE CXX)
  add_executable(cpfe ${cli_src_file})

  # Allow the daemon client to see the project source directory in its include
  # path.
  target_include_directories(cpfe PRIVATE ${PROJECT_SOURCE_DIR})

  # Update the primary binary name.
  set(primary_front_end_target "cpfe-daemon")

  # Make the client depend on the daemon so the cpfe build target still
  # does the expected thing.
  add_dependencies(cpfe cpfe-daemon)
else()
  # Add the main cpfe executable.
  add_executable(cpfe ${MAIN_C_FILE} ${TXT_FILES})
  target_link_libraries(cpfe cpfe-objs)
endif()

add_dependencies(cpfe-all cpfe)

# Expose softfloat.
add_softfloat_to_target("${primary_front_end_target}")
