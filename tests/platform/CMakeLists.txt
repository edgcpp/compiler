# Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
# Exceptions.
# See https://edgcpp.org/LICENSE.txt for license information.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

# Per-platform pass/fail tests of the host interface (src/host_envir.c).
#
# The test driver links the same objects as cpfe (the cpfe-objs object library)
# and is compiled with the same options and macro configuration, so it
# exercises host_envir.c exactly as it is built into the front end.  This
# directory is added from src/CMakeLists.txt so that it inherits the src
# directory's options.  Each case runs in its own process, in its own empty
# scratch directory.  Run them with:
#
#   ctest --test-dir <build-dir> -L host_envir --output-on-failure

# Use the same macro configuration as cpfe (the definitions are directory
# scoped, so they apply to the driver below).
macro_configuration_to_compile_definitions("cpfe")

set(HOST_ENVIR_TEST_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/host_envir_test.c)
set_source_files_properties(${HOST_ENVIR_TEST_SOURCE} PROPERTIES LANGUAGE CXX)
add_executable(host_envir_test ${HOST_ENVIR_TEST_SOURCE})
target_include_directories(host_envir_test PRIVATE ${PROJECT_SOURCE_DIR})
target_link_libraries(host_envir_test cpfe-objs)
add_softfloat_to_target(host_envir_test)

# The test cases.  Every case in the driver's table must be listed here (this
# is checked by the host_envir.registry_in_sync test).
set(HOST_ENVIR_CASES
    path_is_absolute
    path_windows_syntax
    path_components
    path_directory_of
    path_derived_name
    path_combine
    path_replace_suffix
    path_normalize
    path_compare_file_names
    path_compare_dir_names
    cwd_round_trip
    cwd_relative_resolution
    fs_queries
    fs_symlinks
    fs_dir_enumeration
    fs_dir_enumeration_cwd_override
    fs_unique_ids
    fs_non_ascii_names
    io_fopen_results
    io_output_file
    io_read_line
    io_read_line_all_blanks
    io_source_bom
    io_delete_file
    io_delete_missing_file
    io_file_size_missing
    temp_file_round_trip
    mmap_page_size
    mmap_input_file
    mmap_region_growth
    mmap_seek_alignment
    time_timer
    time_display
    time_cpu_limit
    enc_utf8_decode
    enc_ucn_to_utf16
    enc_unicode_to_utf8
    enc_win32_wide_bmp
    enc_win32_wide_non_bmp
    search_path_lists
    search_path_primary_push_pop
    search_path_duplicates
    search_path_default
    misc_crc32
    misc_smemcmp
    misc_terminal_not_tty)

# Cases that are expected to end in a catastrophic error, and the text of the
# message expected (from src/error_msg.txt).  Such a case passes if the
# message is issued, regardless of the exit status.
set(HOST_ENVIR_CATASTROPHE_io_delete_missing_file
    "error while deleting file .*missing\\.txt")
set(HOST_ENVIR_CATASTROPHE_io_file_size_missing
    "cannot determine size of file .*missing\\.txt")

# Known defects in host_envir.c: these cases check the documented (or
# cross-platform) behavior, and currently fail on the hosts listed.  They are
# marked WILL_FAIL there (and labeled known_issue), so that fixing the defect
# makes them fail until this list is updated.
#   fs_dir_enumeration_cwd_override: the POSIX get_file_name_from_dir ignores
#     the working directory override (set_working_directory), unlike the
#     Windows version and every other file system routine.
#   enc_win32_wide_non_bmp: conv_wide_to_utf8 converts each UTF-16 code unit
#     separately, so a surrogate pair becomes two invalid 3-byte sequences.
#   io_read_line_all_blanks: read_line_from_file leaves one blank (instead of
#     an empty line) for a line containing only blanks.
set(HOST_ENVIR_KNOWN_ISSUES io_read_line_all_blanks)
if(WIN32)
  list(APPEND HOST_ENVIR_KNOWN_ISSUES enc_win32_wide_non_bmp)
else()
  list(APPEND HOST_ENVIR_KNOWN_ISSUES fs_dir_enumeration_cwd_override)
endif()

# Each case gets an empty scratch directory, created by a setup fixture so
# that files left behind by an earlier run cannot affect the result.
set(HOST_ENVIR_SCRATCH_ROOT ${CMAKE_CURRENT_BINARY_DIR}/scratch)
# Lists are passed to the scripts below comma separated (a semicolon in a test
# command would split the argument).
string(REPLACE ";" "," HOST_ENVIR_CASES_ARG "${HOST_ENVIR_CASES}")
add_test(NAME host_envir.setup
         COMMAND ${CMAKE_COMMAND}
                 -DSCRATCH_ROOT=${HOST_ENVIR_SCRATCH_ROOT}
                 -DCASES=${HOST_ENVIR_CASES_ARG}
                 -P ${CMAKE_CURRENT_SOURCE_DIR}/make_scratch_dirs.cmake)
set_tests_properties(host_envir.setup PROPERTIES
                     FIXTURES_SETUP host_envir_scratch
                     LABELS host_envir)

foreach(case IN LISTS HOST_ENVIR_CASES)
  set(test_name host_envir.${case})
  set(scratch ${HOST_ENVIR_SCRATCH_ROOT}/${case})
  add_test(NAME ${test_name}
           COMMAND host_envir_test ${case}
           WORKING_DIRECTORY ${scratch})
  set(labels host_envir)
  # The temporary directory is in the scratch directory (TMPDIR on POSIX
  # systems, TMP on Windows); USR_INCLUDE is checked by search_path_default.
  set(environment "TMPDIR=${scratch}/tmp" "TMP=${scratch}/tmp"
                  "USR_INCLUDE=/custom/usr/include")
  set_tests_properties(${test_name} PROPERTIES
                       FIXTURES_REQUIRED host_envir_scratch
                       SKIP_RETURN_CODE 77
                       ENVIRONMENT "${environment}")
  if(DEFINED HOST_ENVIR_CATASTROPHE_${case})
    set_tests_properties(${test_name} PROPERTIES
                         PASS_REGULAR_EXPRESSION
                         "${HOST_ENVIR_CATASTROPHE_${case}}")
  endif()
  if(case IN_LIST HOST_ENVIR_KNOWN_ISSUES)
    set_tests_properties(${test_name} PROPERTIES WILL_FAIL TRUE)
    list(APPEND labels known_issue)
  endif()
  set_tests_properties(${test_name} PROPERTIES LABELS "${labels}")
endforeach()

# Check that every case in the driver is registered above (and vice versa).
add_test(NAME host_envir.registry_in_sync
         COMMAND ${CMAKE_COMMAND}
                 -DDRIVER=$<TARGET_FILE:host_envir_test>
                 -DCASES=${HOST_ENVIR_CASES_ARG}
                 -P ${CMAKE_CURRENT_SOURCE_DIR}/check_registry.cmake)
set_tests_properties(host_envir.registry_in_sync PROPERTIES
                     LABELS host_envir)
