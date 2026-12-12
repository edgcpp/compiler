/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

/*

host_envir_test.c -- Per-platform pass/fail tests of the host_envir.c
                     interface.

This program links the same objects as cpfe (the cpfe-objs object library),
initializes the front end the way cfe_main does, and then runs one named test
case:

  host_envir_test <case>       Run <case>.
  host_envir_test --list       List all case names, one per line.

The exit status is 0 if the case passed, 1 if it failed, and SKIP_STATUS (77)
if the case does not apply to this host or configuration.  Each case is run
in its own process (see CMakeLists.txt), so a case that terminates the
compilation (e.g., via a catastrophic error) cannot affect any other case.

Each case is run with a fresh, empty scratch directory as the current
directory.  Unless the case says otherwise, file names used below are relative
to that directory.

Cases that check behavior that legitimately differs between hosts do so
under the appropriate host configuration macros (EDG_WIN32, __MICROSOFT_OS__,
etc.).  Behavior that differs between hosts but that should not is checked
as the interface documents it; see the "known_issue" label in CMakeLists.txt
for cases currently expected to fail on some hosts.

*/

#include "fe_common.h"
#include "fe_init.h"

#include <errno.h>
#include <signal.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>

#if EDG_WIN32
/* Match the subset of the Windows headers used by host_envir.c. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#include <io.h>
#ifdef _DEBUG
#include <crtdbg.h>
#endif /* ifdef _DEBUG */
#else /* !EDG_WIN32 */
#include <dirent.h>
#include <unistd.h>
#if !MULTIPLE_THREAD_COMPILATION
#include <sys/resource.h>
#endif /* !MULTIPLE_THREAD_COMPILATION */
#endif /* EDG_WIN32 */

USING_NAMESPACE_EDG

#define SKIP_STATUS 77
                        /* The exit status used to indicate that a case does
                           not apply (matches SKIP_RETURN_CODE in
                           CMakeLists.txt). */

#define MAX_PATH_LENGTH 4096
                        /* The size of the buffers used for path names built
                           by the tests. */

static int      num_failures;
                        /* The number of failed checks in the current case. */

static a_boolean
                case_skipped;
                        /* TRUE if the current case was skipped. */

static char     scratch_dir[MAX_PATH_LENGTH];
                        /* The absolute name of the scratch directory (the
                           current directory when the case started). */


/*
Check macros.  These record a failure (with its location) and continue, so
that a single run reports every failed check in the case.
*/
#define CHECK(cond)                                                         \
  ((cond) ? (void)0 : check_failed(__FILE__, __LINE__, #cond))

#define CHECK_STR_EQ(actual, expected)                                      \
  check_str_eq(__FILE__, __LINE__, #actual, (actual), (expected))

#define CHECK_INT_EQ(actual, expected)                                      \
  check_int_eq(__FILE__, __LINE__, #actual, (long long)(actual),            \
               (long long)(expected))


static void check_failed(a_const_char *file,
                         int          line,
                         a_const_char *text)
/*
Record a failed check of the condition "text" at file:line.
*/
{
  fprintf(stderr, "%s:%d: FAILED: %s\n", file, line, text);
  num_failures++;
}  /* check_failed */


static void check_str_eq(a_const_char *file,
                         int          line,
                         a_const_char *text,
                         a_const_char *actual,
                         a_const_char *expected)
/*
Check that the string "actual" (the value of the expression "text") is
equal to "expected".
*/
{
  if (actual == NULL || strcmp(actual, expected) != 0) {
    fprintf(stderr, "%s:%d: FAILED: %s\n  actual:   %s%s%s\n"
                    "  expected: \"%s\"\n", file, line, text,
            actual == NULL ? "" : "\"",
            actual == NULL ? "NULL" : actual,
            actual == NULL ? "" : "\"", expected);
    num_failures++;
  }  /* if */
}  /* check_str_eq */


static void check_int_eq(a_const_char *file,
                         int          line,
                         a_const_char *text,
                         long long    actual,
                         long long    expected)
/*
Check that the integer "actual" (the value of the expression "text") is
equal to "expected".
*/
{
  if (actual != expected) {
    fprintf(stderr, "%s:%d: FAILED: %s\n  actual:   %lld (0x%llx)\n"
                    "  expected: %lld (0x%llx)\n", file, line, text,
            actual, (unsigned long long)actual,
            expected, (unsigned long long)expected);
    num_failures++;
  }  /* if */
}  /* check_int_eq */


static void skip_case(a_const_char *reason)
/*
Mark the current case as not applicable to this host or configuration.
*/
{
  fprintf(stderr, "SKIPPED: %s\n", reason);
  case_skipped = TRUE;
}  /* skip_case */


/*
Host operating system helpers.  These deliberately use the operating system
directly (not host_envir.c) so that the fixtures do not depend on the code
being tested.  File names are UTF-8; on Windows they are converted to UTF-16
so that non-ASCII names are handled independently of the code page.
*/

#if EDG_WIN32

static wchar_t *os_wide_name(a_const_char *name)
/*
Return a pointer to a static buffer holding the UTF-16 form of the UTF-8
string "name".
*/
{
  static wchar_t wide_name[MAX_PATH_LENGTH];

  if (MultiByteToWideChar(CP_UTF8, 0, name, -1, wide_name,
                          MAX_PATH_LENGTH) == 0) {
    fprintf(stderr, "MultiByteToWideChar failed for \"%s\"\n", name);
    exit(EXIT_FAILURE);
  }  /* if */
  return wide_name;
}  /* os_wide_name */

#endif /* EDG_WIN32 */


static FILE *os_fopen(a_const_char *name,
                      a_const_char *mode)
/*
Open the file "name" with the fopen mode "mode".
*/
{
  FILE *f;

#if EDG_WIN32
  wchar_t wide_mode[8];
  size_t  i;

  for (i = 0; mode[i] != '\0' && i < 7; i++) wide_mode[i] = mode[i];
  wide_mode[i] = L'\0';
  f = _wfopen(os_wide_name(name), wide_mode);
#else /* !EDG_WIN32 */
  f = fopen(name, mode);
#endif /* EDG_WIN32 */
  return f;
}  /* os_fopen */


static void os_write_file(a_const_char *name,
                          a_const_char *data,
                          size_t       length)
/*
Create (or replace) the file "name" with the "length" bytes at "data".
Exit if the file cannot be written, since every subsequent check would be
meaningless.
*/
{
  FILE *f = os_fopen(name, "wb");

  if (f == NULL || fwrite(data, 1, length, f) != length || fclose(f) != 0) {
    fprintf(stderr, "Could not write fixture file \"%s\"\n", name);
    exit(EXIT_FAILURE);
  }  /* if */
}  /* os_write_file */


static void os_write_string(a_const_char *name,
                            a_const_char *contents)
/*
Create (or replace) the file "name" containing the string "contents".
*/
{
  os_write_file(name, contents, strlen(contents));
}  /* os_write_string */


static void os_mkdir(a_const_char *name)
/*
Create the directory "name" (it is not an error if it exists already).
*/
{
  int status;

#if EDG_WIN32
  status = _wmkdir(os_wide_name(name));
#else /* !EDG_WIN32 */
  status = mkdir(name, 0777);
#endif /* EDG_WIN32 */
  if (status != 0 && errno != EEXIST) {
    fprintf(stderr, "Could not create fixture directory \"%s\"\n", name);
    exit(EXIT_FAILURE);
  }  /* if */
}  /* os_mkdir */


static a_boolean os_file_exists(a_const_char *name)
/*
Return TRUE if "name" exists in the file system.
*/
{
  a_boolean result;

#if EDG_WIN32
  result = GetFileAttributesW(os_wide_name(name)) != INVALID_FILE_ATTRIBUTES;
#else /* !EDG_WIN32 */
  struct stat buf;
  result = lstat(name, &buf) == 0;
#endif /* EDG_WIN32 */
  return result;
}  /* os_file_exists */


static void os_getcwd(char *buffer)
/*
Put the name of the process's current directory (in UTF-8) into "buffer",
which must have room for MAX_PATH_LENGTH characters.
*/
{
  a_boolean ok;

#if EDG_WIN32
  wchar_t wide_cwd[MAX_PATH_LENGTH];
  ok = _wgetcwd(wide_cwd, MAX_PATH_LENGTH) != NULL &&
       WideCharToMultiByte(CP_UTF8, 0, wide_cwd, -1, buffer, MAX_PATH_LENGTH,
                           NULL, NULL) != 0;
#else /* !EDG_WIN32 */
  ok = getcwd(buffer, MAX_PATH_LENGTH) != NULL;
#endif /* EDG_WIN32 */
  if (!ok) {
    fprintf(stderr, "Could not get the current directory\n");
    exit(EXIT_FAILURE);
  }  /* if */
}  /* os_getcwd */


static int os_count_dir_entries(a_const_char *dir_name)
/*
Return the number of entries (other than "." and "..") in the directory
"dir_name".
*/
{
  int count = 0;

#if EDG_WIN32
  char             pattern[MAX_PATH_LENGTH];
  WIN32_FIND_DATAW find_data;
  HANDLE           handle;

  snprintf(pattern, sizeof(pattern), "%s\\*", dir_name);
  handle = FindFirstFileW(os_wide_name(pattern), &find_data);
  if (handle != INVALID_HANDLE_VALUE) {
    do {
      if (wcscmp(find_data.cFileName, L".") != 0 &&
          wcscmp(find_data.cFileName, L"..") != 0) {
        count++;
      }  /* if */
    } while (FindNextFileW(handle, &find_data));
    (void)FindClose(handle);
  }  /* if */
#else /* !EDG_WIN32 */
  DIR           *dir = opendir(dir_name);
  struct dirent *entry;

  if (dir != NULL) {
    while ((entry = readdir(dir)) != NULL) {
      if (strcmp(entry->d_name, ".") != 0 &&
          strcmp(entry->d_name, "..") != 0) {
        count++;
      }  /* if */
    }  /* while */
    (void)closedir(dir);
  }  /* if */
#endif /* EDG_WIN32 */
  return count;
}  /* os_count_dir_entries */


static a_boolean os_hard_link(a_const_char *existing_name,
                              a_const_char *new_name)
/*
Create the hard link "new_name" to the file "existing_name".  Return TRUE
if successful.
*/
{
  a_boolean result;

#if EDG_WIN32
  wchar_t wide_existing[MAX_PATH_LENGTH];

  wcscpy(wide_existing, os_wide_name(existing_name));
  result = CreateHardLinkW(os_wide_name(new_name), wide_existing, NULL) != 0;
#else /* !EDG_WIN32 */
  result = link(existing_name, new_name) == 0;
#endif /* EDG_WIN32 */
  return result;
}  /* os_hard_link */


static void scratch_path(a_const_char *name,
                         char         *buffer)
/*
Put the absolute name of "name" (relative to the scratch directory) into
"buffer", which must have room for MAX_PATH_LENGTH characters.
*/
{
  int length = snprintf(buffer, MAX_PATH_LENGTH, "%s%s%s", scratch_dir,
#if EDG_WIN32
                        "\\",
#else /* !EDG_WIN32 */
                        "/",
#endif /* EDG_WIN32 */
                        name);

  if (length < 0 || length >= MAX_PATH_LENGTH) {
    fprintf(stderr, "Path name too long: \"%s\"\n", name);
    exit(EXIT_FAILURE);
  }  /* if */
}  /* scratch_path */


static void set_text_buffer(a_text_buffer_ptr buffer,
                            a_const_char      *str)
/*
Set the contents of "buffer" to the null-terminated string "str" (including
the terminator, which is the form expected by the routines that update path
names in place).
*/
{
  reset_text_buffer(buffer);
  add_string_to_text_buffer(buffer, str);
  add_char_to_text_buffer(buffer, '\0');
}  /* set_text_buffer */


/*
=============================================================================
Path name syntax.
=============================================================================
*/

static void test_path_is_absolute(void)
/*
is_absolute_file_name with the host's native path conventions.
*/
{
  CHECK(is_absolute_file_name("/a"));
  CHECK(is_absolute_file_name("/"));
  CHECK(!is_absolute_file_name("a/b"));
  CHECK(!is_absolute_file_name("./a"));
  CHECK(!is_absolute_file_name(""));
#if WINDOWS_PATHS_ALLOWED
  CHECK(is_absolute_file_name("C:\\a"));
  CHECK(is_absolute_file_name("c:/a"));
  CHECK(is_absolute_file_name("\\a"));
  CHECK(is_absolute_file_name("\\\\server\\share"));
#else /* !WINDOWS_PATHS_ALLOWED */
  CHECK(!is_absolute_file_name("C:\\a"));
  CHECK(!is_absolute_file_name("\\a"));
#endif /* WINDOWS_PATHS_ALLOWED */
}  /* test_path_is_absolute */


static void test_path_windows_syntax(void)
/*
The Windows path syntax support, which is controlled at run time by
windows_paths_allowed and backslash_is_also_dir_separator.  It is enabled
here on every host so the Windows path logic is exercised everywhere.
*/
{
  a_boolean saved_windows_paths_allowed = windows_paths_allowed;
  a_boolean saved_backslash = backslash_is_also_dir_separator;

  windows_paths_allowed = TRUE;
  backslash_is_also_dir_separator = TRUE;
  /* Absolute names.  Note that a drive specification makes a name absolute
     even when it is drive-relative ("C:a"). */
  CHECK(is_absolute_file_name("C:\\x"));
  CHECK(is_absolute_file_name("C:x"));
  CHECK(is_absolute_file_name("\\x"));
  CHECK(is_absolute_file_name("\\\\srv\\share"));
  CHECK(!is_absolute_file_name("x\\y"));
  /* Name components. */
  CHECK_STR_EQ(start_of_file_name("C:\\dir\\f.h"), "f.h");
  CHECK_STR_EQ(start_of_file_name("C:f.h"), "f.h");
  CHECK_STR_EQ(start_of_file_name("dir/sub\\f.h"), "f.h");
  CHECK_STR_EQ(start_of_file_name("dir\\sub/f.h"), "f.h");
  CHECK_STR_EQ(suffix_of("C:\\d.d\\f"), "");
  CHECK_STR_EQ(suffix_of("C:\\d\\f.cpp"), ".cpp");
  CHECK_STR_EQ(get_base_name("C:f.h"), "f.h");
  CHECK_STR_EQ(get_base_name("C:"), "");
  CHECK_STR_EQ(get_base_name("C:\\d\\f.h"), "f.h");
  CHECK_STR_EQ(gs_directory_of("C:f.h"), "C:");
  CHECK_STR_EQ(gs_directory_of("C:\\d\\f.h"), "C:\\d\\");
  CHECK_STR_EQ(gs_directory_of("d\\e/f.h"), "d\\e/");
  /* Normalization relative to a drive-qualified working directory. */
  set_working_directory("C:\\base\\dir");
  CHECK_STR_EQ(normalize_file_name("sub\\..\\f.h"), "C:/base/dir/f.h");
  CHECK_STR_EQ(normalize_file_name("..\\f.h"), "C:/base/f.h");
  CHECK_STR_EQ(normalize_file_name("C:\\a\\..\\..\\b"), "C:/b");
  CHECK_STR_EQ(normalize_file_name("\\\\srv\\share\\x"), "//srv/share/x");
#if __MICROSOFT_OS__
  /* On Microsoft systems, the drive of the working directory is used when an
     absolute name has no drive. */
  CHECK_STR_EQ(normalize_file_name("\\abs\\f.h"), "C:/abs/f.h");
#else /* !__MICROSOFT_OS__ */
  CHECK_STR_EQ(normalize_file_name("\\abs\\f.h"), "/abs/f.h");
#endif /* __MICROSOFT_OS__ */
  reset_working_directory();
  windows_paths_allowed = saved_windows_paths_allowed;
  backslash_is_also_dir_separator = saved_backslash;
}  /* test_path_windows_syntax */


static void test_path_components(void)
/*
start_of_file_name, suffix_of, and get_base_name.
*/
{
  a_const_char *name = "file.c";

  CHECK_STR_EQ(start_of_file_name("dir/sub/file.c"), "file.c");
  CHECK(start_of_file_name(name) == name);
  CHECK_STR_EQ(start_of_file_name(FILE_NAME_FOR_STDIN), FILE_NAME_FOR_STDIN);
  CHECK_STR_EQ(suffix_of("dir/sub/file.c"), ".c");
  CHECK_STR_EQ(suffix_of("file"), "");
  CHECK_STR_EQ(suffix_of("dir.d/file"), "");
  CHECK_STR_EQ(suffix_of("a.b.c"), ".c");
  CHECK_STR_EQ(suffix_of(".hidden"), ".hidden");
  CHECK_STR_EQ(suffix_of("dir/"), "");
  CHECK_STR_EQ(get_base_name("a/b"), "b");
  CHECK_STR_EQ(get_base_name("a/b/"), "");
  CHECK_STR_EQ(get_base_name("b"), "b");
#if BACKSLASH_IS_ALSO_DIR_SEPARATOR
  CHECK_STR_EQ(start_of_file_name("dir\\file.c"), "file.c");
#else /* !BACKSLASH_IS_ALSO_DIR_SEPARATOR */
  /* A backslash is an ordinary file name character. */
  CHECK_STR_EQ(start_of_file_name("dir\\file.c"), "dir\\file.c");
#endif /* BACKSLASH_IS_ALSO_DIR_SEPARATOR */
}  /* test_path_components */


static void test_path_directory_of(void)
/*
f_directory_of (in general memory), including reuse of directory strings.
*/
{
  char *dir1;
  char *dir2;

  CHECK_STR_EQ(gs_directory_of("a/b/c.h"), "a/b/");
  CHECK_STR_EQ(gs_directory_of("c.h"), "");
  CHECK_STR_EQ(gs_directory_of("/c.h"), "/");
  CHECK_STR_EQ(gs_directory_of(FILE_NAME_FOR_STDIN), "");
  /* The same directory string is shared between calls. */
  dir1 = gs_directory_of("x/y/one.h");
  dir2 = gs_directory_of("x/y/two.h");
  CHECK(dir1 == dir2);
  CHECK_STR_EQ(dir1, "x/y/");
}  /* test_path_directory_of */


static void test_path_derived_name(void)
/*
derived_name.
*/
{
  CHECK_STR_EQ(derived_name("dir/file.c", ".o"), "file.o");
  CHECK_STR_EQ(derived_name("file", ".ii"), "file.ii");
  CHECK_STR_EQ(derived_name("a.b.c", ".x"), "a.b.x");
  CHECK_STR_EQ(derived_name("dir.d/file", ".o"), "file.o");
  CHECK_STR_EQ(derived_name("dir/file.c", ""), "file");
}  /* test_path_derived_name */


static void test_path_combine(void)
/*
combine_dir_and_file_name and append_to_path_name.  On Microsoft systems a
backslash is used as the separator unless the directory name already uses
forward slashes.
*/
{
  a_text_buffer_ptr buffer = alloc_text_buffer(64);
  a_text_buffer_ptr result;

  result = combine_dir_and_file_name("dir", "f.h", buffer);
  CHECK(result == buffer);
#if __MICROSOFT_OS__
  CHECK_STR_EQ(buffer->buffer, "dir\\f.h");
  CHECK_STR_EQ(combine_dir_and_file_name("dir\\", "f", buffer)->buffer,
               "dir\\f");
#else /* !__MICROSOFT_OS__ */
  CHECK_STR_EQ(buffer->buffer, "dir/f.h");
#if !BACKSLASH_IS_ALSO_DIR_SEPARATOR
  CHECK_STR_EQ(combine_dir_and_file_name("dir\\", "f", buffer)->buffer,
               "dir\\/f");
#endif /* !BACKSLASH_IS_ALSO_DIR_SEPARATOR */
#endif /* __MICROSOFT_OS__ */
  CHECK_STR_EQ(combine_dir_and_file_name("dir/", "f.h", buffer)->buffer,
               "dir/f.h");
  CHECK_STR_EQ(combine_dir_and_file_name("a/b", "f", buffer)->buffer,
               "a/b/f");
  CHECK_STR_EQ(combine_dir_and_file_name("", "f.h", buffer)->buffer, "f.h");
  /* Without a buffer, a shared default buffer is used. */
  CHECK_STR_EQ(combine_dir_and_file_name("a/b", "g", NULL)->buffer, "a/b/g");
  /* Appending more than one component. */
  set_text_buffer(buffer, "top");
  append_to_path_name(buffer, "mid");
  append_to_path_name(buffer, "leaf.h");
#if __MICROSOFT_OS__
  CHECK_STR_EQ(buffer->buffer, "top\\mid\\leaf.h");
#else /* !__MICROSOFT_OS__ */
  CHECK_STR_EQ(buffer->buffer, "top/mid/leaf.h");
#endif /* __MICROSOFT_OS__ */
}  /* test_path_combine */


static void test_path_replace_suffix(void)
/*
replace_file_name_suffix, applied repeatedly to the same buffer.
*/
{
  a_text_buffer_ptr buffer = alloc_text_buffer(64);

  set_text_buffer(buffer, "dir/file.c");
  replace_file_name_suffix("o", buffer);
  CHECK_STR_EQ(buffer->buffer, "dir/file.o");
  replace_file_name_suffix("", buffer);
  CHECK_STR_EQ(buffer->buffer, "dir/file");
  replace_file_name_suffix("cpp", buffer);
  CHECK_STR_EQ(buffer->buffer, "dir/file.cpp");
  set_text_buffer(buffer, "dir.x/file");
  replace_file_name_suffix("c", buffer);
  CHECK_STR_EQ(buffer->buffer, "dir.x/file.c");
}  /* test_path_replace_suffix */


static void test_path_normalize(void)
/*
normalize_file_name with native path conventions.  Normalized names always
use DIRECTORY_SEPARATOR ('/').
*/
{
#if __MICROSOFT_OS__
  set_working_directory("C:\\base\\dir");
  CHECK_STR_EQ(normalize_file_name("x\\..\\y"), "C:/base/dir/y");
  CHECK_STR_EQ(normalize_file_name("..\\z"), "C:/base/z");
  CHECK_STR_EQ(normalize_file_name("/a/b/../c"), "C:/a/c");
  CHECK_STR_EQ(normalize_file_name("D:\\a\\.\\b\\\\c\\"), "D:/a/b/c");
#else /* !__MICROSOFT_OS__ */
  set_working_directory("/base/dir");
  CHECK_STR_EQ(normalize_file_name("x/../y"), "/base/dir/y");
  CHECK_STR_EQ(normalize_file_name("../z"), "/base/z");
  CHECK_STR_EQ(normalize_file_name("/a/b/../c"), "/a/c");
  CHECK_STR_EQ(normalize_file_name("/a/./b//c/"), "/a/b/c");
#endif /* __MICROSOFT_OS__ */
  reset_working_directory();
}  /* test_path_normalize */


static void test_path_compare_file_names(void)
/*
f_compare_file_names (with allocations in general memory).
*/
{
  char quoted[] = "\"inc/a.h\"";
  char angled[] = "<inc/./a.h>";

  CHECK(compare_file_names_general("a/./b.h", "a/b.h") == 0);
  CHECK(compare_file_names_general("x.h", "./x.h") == 0);
  CHECK(compare_file_names_general("a/b.h", "a/c.h") != 0);
  /* The directories do not exist, so they are compared only by name. */
  CHECK(compare_file_names_general("a/b.h", "c/b.h") != 0);
#if __MICROSOFT_OS__
  CHECK(compare_file_names_general("Dir/A.h", "dir/a.H") == 0);
#else /* !__MICROSOFT_OS__ */
  CHECK(compare_file_names_general("Dir/A.h", "dir/a.H") != 0);
#endif /* __MICROSOFT_OS__ */
  /* Names from #include directives, with their delimiters.  The delimiters
     are temporarily overwritten, and must be restored. */
  CHECK(f_compare_file_names(quoted, angled, /*ignore_delimiters=*/TRUE,
                             /*is_partial_file_name=*/TRUE,
                             /*in_general_memory=*/TRUE) == 0);
  CHECK_STR_EQ(quoted, "\"inc/a.h\"");
  CHECK_STR_EQ(angled, "<inc/./a.h>");
#if UNIQUE_FILE_IDENTIFIER_AVAILABLE && !EDG_WIN32
  /* Different names for the same directory compare equal by file
     identity. */
  os_mkdir("real");
  if (symlink("real", "alias") != 0) {
    check_failed(__FILE__, __LINE__, "symlink(\"real\", \"alias\")");
  } else {
    CHECK(compare_file_names_general("real/f.h", "alias/f.h") == 0);
  }  /* if */
#endif /* UNIQUE_FILE_IDENTIFIER_AVAILABLE && !EDG_WIN32 */
}  /* test_path_compare_file_names */


static void test_path_compare_dir_names(void)
/*
compare_dir_names.
*/
{
  CHECK(compare_dir_names("d/sub/..", "d", FALSE) == 0);
  CHECK(compare_dir_names("d/./e", "d/e", FALSE) == 0);
  CHECK(compare_dir_names("x/./y", "x/y", /*is_partial_file_name=*/TRUE)
        == 0);
  CHECK(compare_dir_names("d1", "d2", TRUE) != 0);
  CHECK(compare_dir_names("d1", "d2", FALSE) != 0);
}  /* test_path_compare_dir_names */


/*
=============================================================================
Working directory.
=============================================================================
*/

static void test_cwd_round_trip(void)
/*
get_working_directory, set_working_directory, and reset_working_directory.
The override does not change the process's current directory.
*/
{
  char os_cwd[MAX_PATH_LENGTH];
  char after[MAX_PATH_LENGTH];

  os_getcwd(os_cwd);
  CHECK_STR_EQ(get_working_directory(), os_cwd);
  set_working_directory("/override/dir");
  CHECK_STR_EQ(get_working_directory(), "/override/dir");
  os_getcwd(after);
  CHECK_STR_EQ(after, os_cwd);
  reset_working_directory();
  CHECK_STR_EQ(get_working_directory(), os_cwd);
}  /* test_cwd_round_trip */


static void test_cwd_relative_resolution(void)
/*
Relative file names are resolved against the working directory override.
*/
{
  char          sub_dir[MAX_PATH_LENGTH];
  an_open_file_result open_result;
  FILE          *f;

  os_mkdir("sub");
  os_write_string("sub" DIRECTORY_SEPARATOR_STRING "only_in_sub.txt",
                  "12345");
  CHECK(!file_exists("only_in_sub.txt"));
  scratch_path("sub", sub_dir);
  set_working_directory(sub_dir);
  CHECK(file_exists("only_in_sub.txt"));
  CHECK(is_regular_file("only_in_sub.txt"));
  CHECK(!is_directory("only_in_sub.txt"));
  CHECK_INT_EQ(get_file_size("only_in_sub.txt"), 5);
  f = open_input_file("only_in_sub.txt", /*binary_file=*/TRUE, &open_result);
  CHECK(f != NULL);
  if (f != NULL) (void)fclose(f);
  reset_working_directory();
  CHECK(!file_exists("only_in_sub.txt"));
}  /* test_cwd_relative_resolution */


/*
=============================================================================
File system queries.
=============================================================================
*/

static void test_fs_queries(void)
/*
file_exists, is_regular_file, is_directory, get_file_size, and the
modification time routines.
*/
{
  time_t mod_time = 1;
  char   *time_str;

  os_write_string("f.txt", "hello");
  os_mkdir("d");
  CHECK(file_exists("f.txt"));
  CHECK(file_exists("d"));
  CHECK(!file_exists("missing"));
  CHECK(is_regular_file("f.txt"));
  CHECK(!is_regular_file("d"));
  CHECK(!is_regular_file("missing"));
  CHECK(!is_directory("f.txt"));
  CHECK(is_directory("d"));
  CHECK(!is_directory("missing"));
  CHECK_INT_EQ(get_file_size("f.txt"), 5);
  CHECK(get_file_modification_time("f.txt", &mod_time));
  CHECK(mod_time > time((time_t *)NULL) - 3600 &&
        mod_time < time((time_t *)NULL) + 3600);
  CHECK(!get_file_modification_time("d", &mod_time));
  CHECK(!get_file_modification_time("missing", &mod_time));
  CHECK(mod_time == 0);
  time_str = get_file_modification_time_string("f.txt",
                                               /*strip_newline=*/TRUE);
  CHECK(time_str != NULL && strchr(time_str, '\n') == NULL);
  time_str = get_file_modification_time_string("f.txt",
                                               /*strip_newline=*/FALSE);
  CHECK(time_str != NULL && strchr(time_str, '\n') != NULL);
  CHECK(get_file_modification_time_string("missing", TRUE) == NULL);
}  /* test_fs_queries */


static void test_fs_symlinks(void)
/*
Symbolic links are followed by the file system queries.
*/
{
#if EDG_WIN32
  skip_case("symbolic links require special privileges on Windows");
#else /* !EDG_WIN32 */
  os_write_string("f.txt", "hello");
  os_mkdir("d");
  CHECK(symlink("f.txt", "link_to_file") == 0);
  CHECK(symlink("d", "link_to_dir") == 0);
  CHECK(symlink("nowhere", "dangling") == 0);
  CHECK(is_regular_file("link_to_file"));
  CHECK_INT_EQ(get_file_size("link_to_file"), 5);
  CHECK(is_directory("link_to_dir"));
  CHECK(!is_regular_file("link_to_dir"));
  CHECK(!file_exists("dangling"));
  CHECK(!is_regular_file("dangling"));
#endif /* EDG_WIN32 */
}  /* test_fs_symlinks */


static void check_dir_enumeration(a_const_char *dir_name,
                                  a_const_char *curr_dir_name)
/*
Enumerate the ".pch" files in dir_name (created by the caller to hold a.pch,
b.pch, and some files that should not be found) and check that exactly the
expected files are returned.
*/
{
  int       num_found = 0;
  a_boolean found_a = FALSE;
  a_boolean found_b = FALSE;
  char      *name;

  for (name = get_file_name_from_dir(TRUE, dir_name, ".pch", curr_dir_name);
       name != NULL;
       name = get_file_name_from_dir(FALSE, dir_name, ".pch",
                                     curr_dir_name)) {
    num_found++;
    if (strcmp(name, "a.pch") == 0) {
      found_a = TRUE;
    } else if (strcmp(name, "b.pch") == 0) {
      found_b = TRUE;
    } else {
      fprintf(stderr, "unexpected directory entry \"%s\"\n", name);
    }  /* if */
  }  /* for */
  CHECK(found_a);
  CHECK(found_b);
  CHECK_INT_EQ(num_found, 2);
}  /* check_dir_enumeration */


static void make_enumeration_fixture(a_const_char *dir_name)
/*
Create the directory dir_name containing the files expected by
check_dir_enumeration.
*/
{
  char name[MAX_PATH_LENGTH];
  static a_const_char *const files[] = {
    "a.pch", "b.pch", "c.txt", "d.pch.bak", "pch", NULL
  };
  a_const_char *const *file;

  os_mkdir(dir_name);
  for (file = files; *file != NULL; file++) {
    snprintf(name, sizeof(name), "%s%s%s", dir_name,
             DIRECTORY_SEPARATOR_STRING, *file);
    os_write_string(name, "x");
  }  /* for */
}  /* make_enumeration_fixture */


static void test_fs_dir_enumeration(void)
/*
get_file_name_from_dir with an absolute directory name.
*/
{
  char dir_name[MAX_PATH_LENGTH];

  make_enumeration_fixture("enum");
  scratch_path("enum", dir_name);
  check_dir_enumeration(dir_name, scratch_dir);
}  /* test_fs_dir_enumeration */


static void test_fs_dir_enumeration_cwd_override(void)
/*
get_file_name_from_dir with a directory name relative to the working
directory override.  Like every other file system routine, it should resolve
the name against the override, not against the process's current directory.
*/
{
  char base_dir[MAX_PATH_LENGTH];

  os_mkdir("base");
  make_enumeration_fixture("base" DIRECTORY_SEPARATOR_STRING "inner");
  scratch_path("base", base_dir);
  set_working_directory(base_dir);
  check_dir_enumeration("inner", base_dir);
  reset_working_directory();
}  /* test_fs_dir_enumeration_cwd_override */


static void test_fs_unique_ids(void)
/*
The unique file identifier routines.
*/
{
#if UNIQUE_FILE_IDENTIFIER_AVAILABLE
  a_unique_file_id id_file;
  a_unique_file_id id_link;
  a_unique_file_id id_other;
  a_unique_file_id id_missing1;
  a_unique_file_id id_missing2;

  os_write_string("file", "one");
  os_write_string("other", "two");
  CHECK(os_hard_link("file", "hard_link"));
  get_unique_id_for_file("file", &id_file);
  get_unique_id_for_file("hard_link", &id_link);
  get_unique_id_for_file("other", &id_other);
  get_unique_id_for_file("missing", &id_missing1);
  get_unique_id_for_file("missing", &id_missing2);
  CHECK(same_unique_file_ids(&id_file, &id_link));
  CHECK(hash_unique_file_id(&id_file) == hash_unique_file_id(&id_link));
  CHECK(!same_unique_file_ids(&id_file, &id_other));
  /* Identifiers that could not be determined never compare equal. */
  CHECK(!same_unique_file_ids(&id_missing1, &id_missing2));
  clear_unique_file_id(&id_link);
  CHECK(!same_unique_file_ids(&id_link, &id_link));
#else /* !UNIQUE_FILE_IDENTIFIER_AVAILABLE */
  skip_case("UNIQUE_FILE_IDENTIFIER_AVAILABLE is FALSE");
#endif /* UNIQUE_FILE_IDENTIFIER_AVAILABLE */
}  /* test_fs_unique_ids */


/* A UTF-8 file name with characters outside Latin-1 ("αβγ-日本"). */
#define NON_ASCII_STEM "\xce\xb1\xce\xb2\xce\xb3-\xe6\x97\xa5\xe6\x9c\xac"

static void test_fs_non_ascii_names(void)
/*
File and directory names containing non-ASCII characters.  File names are
UTF-8 internally.
*/
{
  a_const_char        *file_name = NON_ASCII_STEM ".txt";
  a_const_char        *dir_name = NON_ASCII_STEM "-dir";
  an_open_file_result open_result;
  FILE                *f;
  char                buffer[16];
  char                *name;
  a_boolean           found = FALSE;

  os_write_string(file_name, "contents");
  os_mkdir(dir_name);
  CHECK(file_exists(file_name));
  CHECK(is_regular_file(file_name));
  CHECK(!is_directory(file_name));
  CHECK(is_directory(dir_name));
  CHECK_INT_EQ(get_file_size(file_name), 8);
  f = open_input_file(file_name, /*binary_file=*/TRUE, &open_result);
  CHECK(f != NULL);
  if (f != NULL) {
    CHECK(fread(buffer, 1, 8, f) == 8 && memcmp(buffer, "contents", 8) == 0);
    (void)fclose(f);
  }  /* if */
  /* Directory enumeration returns the name in UTF-8. */
  os_write_string(NON_ASCII_STEM "-dir" DIRECTORY_SEPARATOR_STRING
                  NON_ASCII_STEM ".pch", "x");
  for (name = get_file_name_from_dir(TRUE, dir_name, ".pch", scratch_dir);
       name != NULL;
       name = get_file_name_from_dir(FALSE, dir_name, ".pch", scratch_dir)) {
    if (strcmp(name, NON_ASCII_STEM ".pch") == 0) found = TRUE;
  }  /* for */
  CHECK(found);
  delete_file(file_name);
  CHECK(!os_file_exists(file_name));
}  /* test_fs_non_ascii_names */


/*
=============================================================================
File I/O.
=============================================================================
*/

static void test_io_fopen_results(void)
/*
The failure information returned by fopen_with_result.
*/
{
  an_open_file_result open_result;
  FILE                *f;

  f = fopen_with_result("missing.txt", "r", &open_result);
  CHECK(f == NULL);
  CHECK_INT_EQ(open_result.flags, OFR_NOT_FOUND);
  CHECK_INT_EQ(open_result.errno_value, ENOENT);
  f = fopen_with_result("no_such_dir/x.txt", "w", &open_result);
  CHECK(f == NULL);
  CHECK_INT_EQ(open_result.flags, OFR_NOT_FOUND);
  f = fopen_with_result("", "r", &open_result);
  CHECK(f == NULL);
  CHECK_INT_EQ(open_result.flags, OFR_BAD_NAME);
  os_mkdir("d");
  f = fopen_with_result("d", "r", &open_result);
  CHECK(f == NULL);
#if EDG_WIN32
  /* Windows refuses to fopen a directory. */
  CHECK_INT_EQ(open_result.flags, OFR_CANNOT_OPEN);
#else /* !EDG_WIN32 */
  /* POSIX opens the directory; the type check then rejects it. */
  CHECK_INT_EQ(open_result.flags, OFR_IS_DIRECTORY);
#endif /* EDG_WIN32 */
  os_write_string("ok.txt", "ok");
  f = fopen_with_result("ok.txt", "r", &open_result);
  CHECK(f != NULL);
  CHECK_INT_EQ(open_result.flags, 0);
  if (f != NULL) (void)fclose(f);
}  /* test_io_fopen_results */


static void test_io_output_file(void)
/*
open_output_file, okay_as_output_file, and close_output_file.
*/
{
  an_open_file_result open_result;
  FILE                *f;
  int                 errno_value = -1;
  char                buffer[8];

  f = open_output_file("out.bin", /*binary_file=*/TRUE, /*update_mode=*/FALSE,
                       &open_result);
  CHECK(f != NULL);
  if (f != NULL) {
    CHECK(fwrite("abc", 1, 3, f) == 3);
    CHECK(!close_output_file(f, &errno_value));
    CHECK_INT_EQ(errno_value, 0);
  }  /* if */
  CHECK_INT_EQ(get_file_size("out.bin"), 3);
  /* Update mode truncates, and allows reading back what was written. */
  f = open_output_file("out.bin", /*binary_file=*/TRUE, /*update_mode=*/TRUE,
                       &open_result);
  CHECK(f != NULL);
  if (f != NULL) {
    CHECK(fwrite("wxyz", 1, 4, f) == 4);
    rewind(f);
    CHECK(fread(buffer, 1, 8, f) == 4 && memcmp(buffer, "wxyz", 4) == 0);
    CHECK(!close_output_file(f, &errno_value));
  }  /* if */
  CHECK(!close_output_file((FILE *)NULL, &errno_value));
  CHECK_INT_EQ(errno_value, 0);
  /* The primary source file must not be overwritten. */
  CHECK(primary_source_file_name != NULL);
  if (primary_source_file_name != NULL) {
    CHECK(!okay_as_output_file(primary_source_file_name));
    f = open_output_file(primary_source_file_name, TRUE, FALSE, &open_result);
    CHECK(f == NULL);
    CHECK_INT_EQ(open_result.flags, OFR_BAD_NAME);
  }  /* if */
  CHECK(okay_as_output_file("out.bin"));
}  /* test_io_output_file */


static void test_io_read_line(void)
/*
read_line_from_file strips the newline and trailing blanks.
*/
{
  an_open_file_result open_result;
  FILE                *f;

  os_write_string("lines.txt",
                  "one\n  two  \n\nthree   \n\xce\xb1 \nlast");
  f = open_input_file("lines.txt", /*binary_file=*/FALSE, &open_result);
  CHECK(f != NULL);
  if (f != NULL) {
    CHECK_STR_EQ(read_line_from_file(f), "one");
    CHECK_STR_EQ(read_line_from_file(f), "  two");
    CHECK_STR_EQ(read_line_from_file(f), "");
    CHECK_STR_EQ(read_line_from_file(f), "three");
    CHECK_STR_EQ(read_line_from_file(f), "\xce\xb1");
    CHECK_STR_EQ(read_line_from_file(f), "last");
    CHECK(read_line_from_file(f) == NULL);
    (void)fclose(f);
  }  /* if */
}  /* test_io_read_line */


static void test_io_read_line_all_blanks(void)
/*
read_line_from_file returns an empty line for a line of only blanks (as its
trailing blank removal documents).
*/
{
  an_open_file_result open_result;
  FILE                *f;

  os_write_string("blanks.txt", "   \nx\n");
  f = open_input_file("blanks.txt", /*binary_file=*/FALSE, &open_result);
  CHECK(f != NULL);
  if (f != NULL) {
    CHECK_STR_EQ(read_line_from_file(f), "");
    CHECK_STR_EQ(read_line_from_file(f), "x");
    (void)fclose(f);
  }  /* if */
}  /* test_io_read_line_all_blanks */


#if UNICODE_SOURCE_SUPPORTED

static void check_source_bom(a_const_char          *name,
                             a_const_char          *contents,
                             size_t                length,
                             a_unicode_source_kind expected_kind,
                             int                   expected_next_char)
/*
Create the file "name" with the given contents, open it with
open_source_file, and check the Unicode kind detected and the next character
read (EOF if none).
*/
{
  an_open_file_result   open_result;
  a_unicode_source_kind kind = usk_none;
  FILE                  *f;

  os_write_file(name, contents, length);
  f = open_source_file(name, &open_result, &kind);
  CHECK(f != NULL);
  if (f != NULL) {
    if (kind != expected_kind || getc(f) != expected_next_char) {
      fprintf(stderr, "  for source file \"%s\"\n", name);
      check_failed(__FILE__, __LINE__,
                   "kind == expected_kind && getc(f) == expected_next_char");
    }  /* if */
    (void)fclose(f);
  }  /* if */
}  /* check_source_bom */

#endif /* UNICODE_SOURCE_SUPPORTED */


static void test_io_source_bom(void)
/*
open_source_file and reopen_source_file detect (and skip) byte order marks.
*/
{
#if UNICODE_SOURCE_SUPPORTED
  a_unicode_source_kind kind = usk_none;
  FILE                  *f;

  check_for_byte_order_mark = TRUE;
  check_source_bom("plain.c", "int", 3, default_unicode_source_kind, 'i');
  check_source_bom("utf8.c", "\xef\xbb\xbfint", 6, usk_utf8, 'i');
  check_source_bom("le.c", "\xff\xfei\0", 4, usk_utf16LE, 'i');
  check_source_bom("be.c", "\xfe\xff\0i", 4, usk_utf16BE, 0);
  /* The start of a byte order mark that is not completed is not skipped. */
  check_source_bom("partial.c", "\xef\xbbx", 3, default_unicode_source_kind,
                   0xef);
  check_source_bom("empty.c", "", 0, default_unicode_source_kind, EOF);
  f = reopen_source_file("utf8.c", &kind);
  CHECK(f != NULL);
  if (f != NULL) {
    CHECK(kind == usk_utf8);
    CHECK_INT_EQ(getc(f), 'i');
    (void)fclose(f);
  }  /* if */
#else /* !UNICODE_SOURCE_SUPPORTED */
  skip_case("UNICODE_SOURCE_SUPPORTED is FALSE");
#endif /* UNICODE_SOURCE_SUPPORTED */
}  /* test_io_source_bom */


static void test_io_delete_file(void)
/*
delete_file.
*/
{
  os_write_string("doomed.txt", "x");
  delete_file("doomed.txt");
  CHECK(!os_file_exists("doomed.txt"));
}  /* test_io_delete_file */


static void test_io_delete_missing_file(void)
/*
delete_file of a file that does not exist is a catastrophic error (the
expected message is checked by CMakeLists.txt).
*/
{
  delete_file("missing.txt");
  check_failed(__FILE__, __LINE__, "delete_file did not terminate");
}  /* test_io_delete_missing_file */


static void test_io_file_size_missing(void)
/*
get_file_size of a file that does not exist is a catastrophic error (the
expected message is checked by CMakeLists.txt).
*/
{
  (void)get_file_size("missing.txt");
  check_failed(__FILE__, __LINE__, "get_file_size did not terminate");
}  /* test_io_file_size_missing */


/*
=============================================================================
Temporary files.
=============================================================================
*/

static void test_temp_file_round_trip(void)
/*
open_temp_file and close_temp_file.  CMakeLists.txt points TMPDIR and TMP at
"tmp" in the scratch directory.  On POSIX systems the file is unlinked as
soon as it is created; on Microsoft systems it is deleted when it is closed.
The front end initialization may itself have temporary files open, so the
directory entries are counted relative to the initial state.
*/
{
  static const char data[] = { 'p', 'a', 'y', '\0', '\1', '\xff', '\r', '\n' };
  char              buffer[sizeof(data)];
  char              line[16];
  FILE              *f;
  int               initial_count = os_count_dir_entries("tmp");

  f = open_temp_file(/*binary_file=*/TRUE);
  CHECK(f != NULL);
  if (f != NULL) {
#if __MICROSOFT_OS__
    CHECK_INT_EQ(os_count_dir_entries("tmp"), initial_count + 1);
#else /* !__MICROSOFT_OS__ */
    CHECK_INT_EQ(os_count_dir_entries("tmp"), initial_count);
#endif /* __MICROSOFT_OS__ */
    CHECK(fwrite(data, 1, sizeof(data), f) == sizeof(data));
    rewind(f);
    CHECK(fread(buffer, 1, sizeof(buffer), f) == sizeof(data) &&
          memcmp(buffer, data, sizeof(data)) == 0);
    close_temp_file(f);
  }  /* if */
  CHECK_INT_EQ(os_count_dir_entries("tmp"), initial_count);
  f = open_temp_file(/*binary_file=*/FALSE);
  CHECK(f != NULL);
  if (f != NULL) {
    CHECK(fputs("line\n", f) >= 0);
    rewind(f);
    CHECK(fgets(line, sizeof(line), f) != NULL);
    CHECK_STR_EQ(line, "line\n");
    close_temp_file(f);
  }  /* if */
  CHECK_INT_EQ(os_count_dir_entries("tmp"), initial_count);
}  /* test_temp_file_round_trip */


/*
=============================================================================
Memory mapping.
=============================================================================
*/

static void test_mmap_page_size(void)
/*
get_page_size and do_page_alignment.
*/
{
#if USE_MMAP_FOR_MEMORY_REGIONS
  size_t page_size = get_page_size();

  CHECK(page_size > 0 && (page_size & (page_size - 1)) == 0);
  CHECK(HOST_ALLOCATION_INCREMENT % page_size == 0);
  CHECK_INT_EQ(do_page_alignment(0), 0);
  CHECK_INT_EQ(do_page_alignment(1), page_size);
  CHECK_INT_EQ(do_page_alignment(page_size), page_size);
  CHECK_INT_EQ(do_page_alignment(page_size + 1), 2 * page_size);
#else /* !USE_MMAP_FOR_MEMORY_REGIONS */
  skip_case("USE_MMAP_FOR_MEMORY_REGIONS is FALSE");
#endif /* USE_MMAP_FOR_MEMORY_REGIONS */
}  /* test_mmap_page_size */


static void test_mmap_input_file(void)
/*
open_mapped_input_file and map_input_file_to_region, read-only and
copy-on-write, at a nonzero (page-aligned) offset.
*/
{
#if USE_MMAP_FOR_MEMORY_REGIONS
  size_t              page_size = get_page_size();
  size_t              file_size = 2 * page_size + 100;
  char                *data = (char *)malloc(file_size);
  an_open_file_result open_result;
  FILE                *f;
  size_t              i;

  for (i = 0; i < file_size; i++) data[i] = (char)((i * 7 + 3) & 0xff);
  os_write_file("map.bin", data, file_size);
  f = open_input_file("map.bin", /*binary_file=*/TRUE, &open_result);
  CHECK(f != NULL);
  if (f != NULL) {
    a_mapped_input_file mapped = open_mapped_input_file("map.bin", f);
    char                *addr;

    addr = (char *)map_input_file_to_region(mapped, /*read_only=*/TRUE,
                                            page_size, page_size + 100,
                                            NULL, "map.bin");
    CHECK(addr != NULL);
    if (addr != NULL) {
      CHECK(memcmp(addr, data + page_size, page_size + 100) == 0);
      unmap_memory(addr, page_size + 100);
    }  /* if */
    /* A writable mapping is private: changes do not reach the file. */
    addr = (char *)map_input_file_to_region(mapped, /*read_only=*/FALSE,
                                            0, page_size, NULL, "map.bin");
    CHECK(addr != NULL);
    if (addr != NULL) {
      CHECK(memcmp(addr, data, page_size) == 0);
      addr[0] = (char)~data[0];
      unmap_memory(addr, page_size);
    }  /* if */
    close_mapped_input_file(mapped);
    rewind(f);
    CHECK_INT_EQ(getc(f), (unsigned char)data[0]);
    (void)fclose(f);
  }  /* if */
  free(data);
#else /* !USE_MMAP_FOR_MEMORY_REGIONS */
  skip_case("USE_MMAP_FOR_MEMORY_REGIONS is FALSE");
#endif /* USE_MMAP_FOR_MEMORY_REGIONS */
}  /* test_mmap_input_file */


static void test_mmap_region_growth(void)
/*
open_memory_region_tmp_file and map_memory_region_file, extending a region
in place.  The system may decline to extend the region at the requested
address (callers handle that by starting a new region), but if it does
extend it, the new block must be contiguous and must not disturb the first.
*/
{
#if USE_MMAP_FOR_MEMORY_REGIONS
  size_t         increment = get_page_size();
  an_mmap_handle handle = open_memory_region_tmp_file();
  unsigned char  *base;
  unsigned char  *next;

  base = (unsigned char *)map_memory_region_file(handle, NULL, 0, increment,
                                                 0);
  CHECK(base != NULL);
  if (base != NULL) {
    memset(base, 0xa5, increment);
    next = (unsigned char *)map_memory_region_file(handle, base, increment,
                                                   increment, increment);
    if (next == NULL) {
      fprintf(stderr, "note: region could not be extended in place\n");
    } else {
      CHECK(next == base + increment);
      memset(next, 0x5a, increment);
      unmap_memory(next, increment);
    }  /* if */
    CHECK(base[0] == 0xa5 && base[increment - 1] == 0xa5);
    unmap_memory(base, increment);
  }  /* if */
#else /* !USE_MMAP_FOR_MEMORY_REGIONS */
  skip_case("USE_MMAP_FOR_MEMORY_REGIONS is FALSE");
#endif /* USE_MMAP_FOR_MEMORY_REGIONS */
}  /* test_mmap_region_growth */


static void test_mmap_seek_alignment(void)
/*
seek_to_page_alignment.
*/
{
#if USE_MMAP_FOR_MEMORY_REGIONS
  size_t page_size = get_page_size();
  FILE   *f = os_fopen("seek.bin", "w+b");

  CHECK(f != NULL);
  if (f != NULL) {
    CHECK_INT_EQ(seek_to_page_alignment(f), 0);
    CHECK(fwrite("0123456789", 1, 10, f) == 10);
    CHECK_INT_EQ(seek_to_page_alignment(f), page_size);
    CHECK_INT_EQ(ftell(f), page_size);
    (void)fclose(f);
  }  /* if */
#else /* !USE_MMAP_FOR_MEMORY_REGIONS */
  skip_case("USE_MMAP_FOR_MEMORY_REGIONS is FALSE");
#endif /* USE_MMAP_FOR_MEMORY_REGIONS */
}  /* test_mmap_seek_alignment */


/*
=============================================================================
Timing.
=============================================================================
*/

static void burn_cpu(a_timer *start,
                     a_timer *end)
/*
Get a timer value in *start, use about 0.2 seconds of processor time, and
get a timer value in *end.
*/
{
  clock_t           start_clock;
  volatile unsigned counter = 0;

  get_timer(start);
  start_clock = clock();
  while (clock() - start_clock < CLOCKS_PER_SEC / 5) counter++;
  get_timer(end);
}  /* burn_cpu */


static void test_time_timer(void)
/*
get_timer measures processor time in milliseconds and wall clock time in
seconds.
*/
{
  a_timer start;
  a_timer end;
  time_t  now;

  burn_cpu(&start, &end);
  now = time((time_t *)NULL);
  CHECK(end.cpu_time >= start.cpu_time + 100);
  CHECK(end.cpu_time < start.cpu_time + 60000);
  CHECK(end.real_time >= start.real_time);
  CHECK((time_t)end.real_time <= now && (time_t)end.real_time + 60 >= now);
}  /* test_time_timer */


static void test_time_display(void)
/*
display_time_used writes a labeled line to f_error.
*/
{
  a_timer start;
  a_timer end;
  FILE    *saved_f_error = f_error;
  FILE    *f = os_fopen("display.txt", "w+");
  char    line[256];

  burn_cpu(&start, &end);
  CHECK(f != NULL);
  if (f != NULL) {
    f_error = f;
    display_time_used("Probe phase", &start, &end);
    f_error = saved_f_error;
    rewind(f);
    CHECK(fgets(line, sizeof(line), f) != NULL);
    CHECK(strncmp(line, "Probe phase", 11) == 0);
    CHECK(strstr(line, "(CPU)") != NULL && strstr(line, "(elapsed)") != NULL);
    (void)fclose(f);
  }  /* if */
}  /* test_time_display */


static void test_time_cpu_limit(void)
/*
set_cpu_time_limit.
*/
{
#if !EDG_WIN32 && !MULTIPLE_THREAD_COMPILATION
  struct rlimit limit;

  set_cpu_time_limit(3600);
  CHECK(getrlimit(RLIMIT_CPU, &limit) == 0);
  CHECK_INT_EQ(limit.rlim_cur, 3600);
#else /* !(!EDG_WIN32 && !MULTIPLE_THREAD_COMPILATION) */
  skip_case("set_cpu_time_limit is not available in this configuration");
#endif /* !EDG_WIN32 && !MULTIPLE_THREAD_COMPILATION */
}  /* test_time_cpu_limit */


/*
=============================================================================
Character encodings.
=============================================================================
*/

#define UTF8_DECODING_TESTABLE                                              \
  (MULTIBYTE_CHARS_IN_SOURCE_SUPPORTED && UNICODE_SOURCE_SUPPORTED &&       \
   !USE_OWN_SJIS_MULTIBYTE_CHAR_PROCESSING && !EDG_MULTIBYTE_CHAR_TEST_MODE)

#if UTF8_DECODING_TESTABLE

static void check_utf8_decode(a_const_char  *mb,
                              int           expected_length,
                              unsigned long expected_char,
                              a_boolean     expected_err)
/*
Check the result of decoding the UTF-8 sequence at mb.
*/
{
  unsigned long wc = 12345;
  a_boolean     err = !expected_err;
  int           length;

  length = mbc_to_wide_char(mb, &wc, &err, /*is_native=*/FALSE);
  if (length != expected_length || wc != expected_char ||
      err != expected_err) {
    fprintf(stderr, "  decoding UTF-8 for U+%04lX: length %d, char U+%04lX, "
                    "err %d\n", expected_char, length, wc, (int)err);
    check_failed(__FILE__, __LINE__, "UTF-8 decoding");
  }  /* if */
  if (!expected_err) {
    err = TRUE;
    CHECK_INT_EQ(f_mbc_length(mb, &err, /*is_native=*/FALSE),
                 expected_length);
    CHECK(!err);
  }  /* if */
}  /* check_utf8_decode */

#endif /* UTF8_DECODING_TESTABLE */


static void test_enc_utf8_decode(void)
/*
mbc_to_wide_char and f_mbc_length for UTF-8 (non-native) input.
*/
{
#if UTF8_DECODING_TESTABLE
  check_utf8_decode("A", 1, 0x41, FALSE);
  check_utf8_decode("\xc3\xa9", 2, 0xe9, FALSE);
  check_utf8_decode("\xe2\x82\xac", 3, 0x20ac, FALSE);
  check_utf8_decode("\xf0\x9f\x98\x80", 4, 0x1f600, FALSE);
  /* Continuation bytes without a lead byte are skipped together. */
  check_utf8_decode("\x80\x80" "A", 2, 0, TRUE);
  /* A truncated sequence is an error. */
  check_utf8_decode("\xe2\x82" "A", 2, 0, TRUE);
#else /* !UTF8_DECODING_TESTABLE */
  skip_case("UTF-8 decoding is not configured");
#endif /* UTF8_DECODING_TESTABLE */
}  /* test_enc_utf8_decode */


static void test_enc_ucn_to_utf16(void)
/*
ucn_to_utf16.
*/
{
  unsigned short units[2] = { 0, 0 };

  CHECK_INT_EQ(ucn_to_utf16(0x41, units), 1);
  CHECK_INT_EQ(units[0], 0x41);
  CHECK_INT_EQ(ucn_to_utf16(0xffff, units), 1);
  CHECK_INT_EQ(units[0], 0xffff);
  CHECK_INT_EQ(ucn_to_utf16(0x10000, units), 2);
  CHECK_INT_EQ(units[0], 0xd800);
  CHECK_INT_EQ(units[1], 0xdc00);
  CHECK_INT_EQ(ucn_to_utf16(0x1f600, units), 2);
  CHECK_INT_EQ(units[0], 0xd83d);
  CHECK_INT_EQ(units[1], 0xde00);
  CHECK_INT_EQ(ucn_to_utf16(0x10ffff, units), 2);
  CHECK_INT_EQ(units[0], 0xdbff);
  CHECK_INT_EQ(units[1], 0xdfff);
  CHECK_INT_EQ(ucn_to_utf16(0x110000, units), 0);
}  /* test_enc_ucn_to_utf16 */


static void test_enc_unicode_to_utf8(void)
/*
unicode_to_utf8, including a round trip through the UTF-8 decoder.
*/
{
  static const unsigned long code_points[] = {
    0x41, 0x7f, 0x80, 0xe9, 0x7ff, 0x800, 0x20ac, 0xffff, 0x10000, 0x1f600,
    0x10ffff
  };
  static const unsigned expected_lengths[] = {
    1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4
  };
  unsigned char bytes[4];
  size_t        i;

  CHECK_INT_EQ(unicode_to_utf8(0x20ac, bytes), 3);
  CHECK(bytes[0] == 0xe2 && bytes[1] == 0x82 && bytes[2] == 0xac);
  CHECK_INT_EQ(unicode_to_utf8(0x1f600, bytes), 4);
  CHECK(bytes[0] == 0xf0 && bytes[1] == 0x9f && bytes[2] == 0x98 &&
        bytes[3] == 0x80);
  for (i = 0; i < sizeof(code_points) / sizeof(code_points[0]); i++) {
    unsigned length = unicode_to_utf8(code_points[i], bytes);
    CHECK_INT_EQ(length, expected_lengths[i]);
#if UTF8_DECODING_TESTABLE
    { char          mb[5];
      unsigned long wc = 0;
      a_boolean     err = TRUE;
      memcpy(mb, bytes, length);
      mb[length] = '\0';
      CHECK_INT_EQ(mbc_to_wide_char(mb, &wc, &err, FALSE), length);
      CHECK_INT_EQ(wc, code_points[i]);
      CHECK(!err);
    }
#endif /* UTF8_DECODING_TESTABLE */
  }  /* for */
}  /* test_enc_unicode_to_utf8 */


static void test_enc_win32_wide_bmp(void)
/*
The Windows UTF-8/UTF-16 conversions for characters in the Basic
Multilingual Plane.
*/
{
#if EDG_WIN32 && UNICODE_SOURCE_SUPPORTED
  wchar_t *wide;

  /* ASCII names need no translation. */
  CHECK(translate_filename_to_wchar("plain.txt") == NULL);
  wide = translate_filename_to_wchar("\xce\xb1\xe2\x82\xac.txt");
  CHECK(wide != NULL);
  if (wide != NULL) CHECK(wcscmp(wide, L"\x03b1\x20ac.txt") == 0);
  wide = conv_utf8_to_wchar("plain");
  CHECK(wcscmp(wide, L"plain") == 0);
  CHECK_STR_EQ(conv_wide_to_utf8((wchar_t *)L"\x03b1\x20ac.txt"),
               "\xce\xb1\xe2\x82\xac.txt");
#else /* !(EDG_WIN32 && UNICODE_SOURCE_SUPPORTED) */
  skip_case("Windows wide character conversions are not configured");
#endif /* EDG_WIN32 && UNICODE_SOURCE_SUPPORTED */
}  /* test_enc_win32_wide_bmp */


static void test_enc_win32_wide_non_bmp(void)
/*
The Windows UTF-8/UTF-16 conversions for characters outside the Basic
Multilingual Plane (which are surrogate pairs in UTF-16).
*/
{
#if EDG_WIN32 && UNICODE_SOURCE_SUPPORTED
  wchar_t *wide = conv_utf8_to_wchar("\xf0\x9f\x98\x80");

  CHECK(wide[0] == 0xd83d && wide[1] == 0xde00 && wide[2] == 0);
  CHECK_STR_EQ(conv_wide_to_utf8((wchar_t *)L"\xd83d\xde00"),
               "\xf0\x9f\x98\x80");
#else /* !(EDG_WIN32 && UNICODE_SOURCE_SUPPORTED) */
  skip_case("Windows wide character conversions are not configured");
#endif /* EDG_WIN32 && UNICODE_SOURCE_SUPPORTED */
}  /* test_enc_win32_wide_non_bmp */


/*
=============================================================================
Search paths.
=============================================================================
*/

static int search_path_length(a_directory_name_entry_ptr dnep)
/*
Return the number of entries on the search path starting at dnep.
*/
{
  int length = 0;

  for (; dnep != NULL; dnep = dnep->next) length++;
  return length;
}  /* search_path_length */


static void test_search_path_lists(void)
/*
add_to_specified_include_search_path, add_to_front_of_include_search_path,
and add_to_template_search_path.
*/
{
  a_directory_name_entry_ptr head = NULL;
  a_directory_name_entry_ptr tail = NULL;
  a_directory_name_entry_ptr dnep;

  add_to_specified_include_search_path("a", FALSE, &head, &tail);
  add_to_specified_include_search_path("b", TRUE, &head, &tail);
  add_to_front_of_include_search_path("c", &head, &tail);
  CHECK_INT_EQ(search_path_length(head), 3);
  if (search_path_length(head) == 3) {
    CHECK_STR_EQ(head->dir_name, "c");
    CHECK_STR_EQ(head->next->dir_name, "a");
    CHECK(!head->next->system_include_dir);
    CHECK_STR_EQ(head->next->next->dir_name, "b");
    CHECK(head->next->next->system_include_dir);
    CHECK(tail == head->next->next);
  }  /* if */
  /* Adding to the front of an empty list also sets the tail. */
  head = tail = NULL;
  add_to_front_of_include_search_path("only", &head, &tail);
  CHECK(head != NULL && head == tail);
  /* Template search path entries are added at the end. */
  add_to_template_search_path("t1");
  add_to_template_search_path("t2");
  for (dnep = template_search_path;
       dnep != NULL && dnep->next != NULL && dnep->next->next != NULL;
       dnep = dnep->next) {
  }  /* for */
  CHECK(dnep != NULL && dnep->next != NULL);
  if (dnep != NULL && dnep->next != NULL) {
    CHECK_STR_EQ(dnep->dir_name, "t1");
    CHECK_STR_EQ(dnep->next->dir_name, "t2");
  }  /* if */
}  /* test_search_path_lists */


static void test_search_path_primary_push_pop(void)
/*
push_primary_include_search_dir and pop_primary_include_search_dir under the
replace-restore and stack models, and with -I- in effect.
*/
{
  a_directory_name_entry_ptr saved_incl = incl_search_path;
  a_directory_name_entry_ptr saved_end_incl = end_incl_search_path;
  a_directory_name_entry_ptr saved_embed = embed_search_path;
  a_directory_name_entry_ptr saved_end_embed = end_embed_search_path;
  a_boolean saved_stack = stack_referenced_include_directories;
  a_boolean saved_put_dir =
                       put_dir_of_each_opened_source_file_on_incl_search_path;

  incl_search_path = end_incl_search_path = NULL;
  embed_search_path = end_embed_search_path = NULL;
  add_to_specified_include_search_path("primary", FALSE, &incl_search_path,
                                       &end_incl_search_path);
  add_to_specified_include_search_path("other", TRUE, &incl_search_path,
                                       &end_incl_search_path);
  add_to_specified_include_search_path("primary", FALSE, &embed_search_path,
                                       &end_embed_search_path);
  put_dir_of_each_opened_source_file_on_incl_search_path = TRUE;
  /* Replace-restore model. */
  stack_referenced_include_directories = FALSE;
  push_primary_include_search_dir("pushed", TRUE);
  CHECK_STR_EQ(incl_search_path->dir_name, "pushed");
  CHECK(incl_search_path->system_include_dir);
  CHECK_STR_EQ(embed_search_path->dir_name, "pushed");
  CHECK_INT_EQ(search_path_length(incl_search_path), 2);
  pop_primary_include_search_dir("primary", FALSE);
  CHECK_STR_EQ(incl_search_path->dir_name, "primary");
  CHECK(!incl_search_path->system_include_dir);
  CHECK_INT_EQ(search_path_length(incl_search_path), 2);
  /* Stack model. */
  stack_referenced_include_directories = TRUE;
  push_primary_include_search_dir("pushed", FALSE);
  CHECK_INT_EQ(search_path_length(incl_search_path), 3);
  CHECK_STR_EQ(incl_search_path->dir_name, "pushed");
  CHECK_STR_EQ(incl_search_path->next->dir_name, "primary");
  CHECK_STR_EQ(embed_search_path->dir_name, "pushed");
  pop_primary_include_search_dir("primary", FALSE);
  CHECK_INT_EQ(search_path_length(incl_search_path), 2);
  CHECK_STR_EQ(incl_search_path->dir_name, "primary");
  CHECK_STR_EQ(embed_search_path->dir_name, "primary");
  /* With -I-, the search path is not changed. */
  put_dir_of_each_opened_source_file_on_incl_search_path = FALSE;
  push_primary_include_search_dir("ignored", TRUE);
  CHECK_STR_EQ(incl_search_path->dir_name, "primary");
  CHECK_INT_EQ(search_path_length(incl_search_path), 2);
  incl_search_path = saved_incl;
  end_incl_search_path = saved_end_incl;
  embed_search_path = saved_embed;
  end_embed_search_path = saved_end_embed;
  stack_referenced_include_directories = saved_stack;
  put_dir_of_each_opened_source_file_on_incl_search_path = saved_put_dir;
}  /* test_search_path_primary_push_pop */


static void test_search_path_duplicates(void)
/*
remove_duplicate_include_dirs.
*/
{
  a_directory_name_entry_ptr saved_incl = incl_search_path;
  a_directory_name_entry_ptr saved_end_incl = end_incl_search_path;
  a_directory_name_entry_ptr boundary = NULL;

  /* All include directories: later duplicates are removed. */
  incl_search_path = end_incl_search_path = NULL;
  add_to_include_search_path("a", FALSE);
  add_to_include_search_path("b", FALSE);
  add_to_include_search_path("a/.", FALSE);
  add_to_include_search_path("c", FALSE);
  remove_duplicate_include_dirs(&boundary, /*sys_includes_only=*/FALSE);
  CHECK_INT_EQ(search_path_length(incl_search_path), 3);
  if (search_path_length(incl_search_path) == 3) {
    CHECK_STR_EQ(incl_search_path->dir_name, "a");
    CHECK_STR_EQ(incl_search_path->next->dir_name, "b");
    CHECK_STR_EQ(incl_search_path->next->next->dir_name, "c");
  }  /* if */
  /* System include directories: a non-system entry that duplicates a system
     entry is removed (with a warning), even if it comes first. */
  incl_search_path = end_incl_search_path = NULL;
  add_to_include_search_path("x", FALSE);
  add_to_include_search_path("y", TRUE);
  add_to_include_search_path("x", TRUE);
  remove_duplicate_include_dirs(&boundary, /*sys_includes_only=*/TRUE);
  CHECK_INT_EQ(search_path_length(incl_search_path), 2);
  if (search_path_length(incl_search_path) == 2) {
    CHECK_STR_EQ(incl_search_path->dir_name, "y");
    CHECK_STR_EQ(incl_search_path->next->dir_name, "x");
    CHECK(incl_search_path->next->system_include_dir);
  }  /* if */
  incl_search_path = saved_incl;
  end_incl_search_path = saved_end_incl;
}  /* test_search_path_duplicates */


static void test_search_path_default(void)
/*
add_default_include_search_path uses USR_INCLUDE (set by CMakeLists.txt).
*/
{
#if NO_USR_INCLUDE
  skip_case("NO_USR_INCLUDE is TRUE");
#else /* !NO_USR_INCLUDE */
  a_directory_name_entry_ptr head = NULL;
  a_directory_name_entry_ptr tail = NULL;

  add_default_include_search_path(&head, &tail);
  CHECK(head != NULL);
  if (head != NULL) {
    CHECK_STR_EQ(head->dir_name, "/custom/usr/include");
    CHECK(head->system_include_dir);
  }  /* if */
#endif /* NO_USR_INCLUDE */
}  /* test_search_path_default */


/*
=============================================================================
Miscellaneous.
=============================================================================
*/

static void test_misc_crc32(void)
/*
crc_32 (the CRC used by ZMODEM and PKZIP), including chained computation.
*/
{
  CHECK_INT_EQ(crc_32("123456789", 0), 0xcbf43926UL);
  CHECK_INT_EQ(crc_32("6789", crc_32("12345", 0)), 0xcbf43926UL);
  CHECK_INT_EQ(crc_32("", 0), 0);
  CHECK_INT_EQ(crc_32("The quick brown fox jumps over the lazy dog", 0),
               0x414fa339UL);
}  /* test_misc_crc32 */


static void test_misc_smemcmp(void)
/*
smemcmp compares bytes as unsigned and stops at the first difference.
*/
{
  CHECK(smemcmp("abc", "abc", 3) == 0);
  CHECK(smemcmp("abc", "abd", 3) < 0);
  CHECK(smemcmp("abd", "abc", 3) > 0);
  CHECK(smemcmp("\xff", "\x01", 1) > 0);
  CHECK(smemcmp("abc", "abd", 2) == 0);
  CHECK(smemcmp("x", "y", 0) == 0);
  /* The strings differ before the end of the shorter one; nothing past the
     difference may be read. */
  CHECK(smemcmp("a", "b", 1000) < 0);
}  /* test_misc_smemcmp */


static void test_misc_terminal_not_tty(void)
/*
terminal_is_color_capable is FALSE when diagnostics are not going to a
terminal.
*/
{
  FILE *saved_f_error = f_error;
  FILE *f = os_fopen("not_a_tty.txt", "w");

  CHECK(f != NULL);
  f_error = f;
  CHECK(!terminal_is_color_capable());
  f_error = (FILE *)NULL;
  CHECK(!terminal_is_color_capable());
  f_error = saved_f_error;
  if (f != NULL) (void)fclose(f);
}  /* test_misc_terminal_not_tty */


/*
=============================================================================
Driver.
=============================================================================
*/

typedef struct a_test_case {
  a_const_char  *name;
                        /* The name of the case, as given on the command
                           line (and registered in CMakeLists.txt). */
  void          (*func)(void);
                        /* The routine that runs the case. */
} a_test_case;

static const a_test_case test_cases[] = {
  { "path_is_absolute",              test_path_is_absolute },
  { "path_windows_syntax",           test_path_windows_syntax },
  { "path_components",               test_path_components },
  { "path_directory_of",             test_path_directory_of },
  { "path_derived_name",             test_path_derived_name },
  { "path_combine",                  test_path_combine },
  { "path_replace_suffix",           test_path_replace_suffix },
  { "path_normalize",                test_path_normalize },
  { "path_compare_file_names",       test_path_compare_file_names },
  { "path_compare_dir_names",        test_path_compare_dir_names },
  { "cwd_round_trip",                test_cwd_round_trip },
  { "cwd_relative_resolution",       test_cwd_relative_resolution },
  { "fs_queries",                    test_fs_queries },
  { "fs_symlinks",                   test_fs_symlinks },
  { "fs_dir_enumeration",            test_fs_dir_enumeration },
  { "fs_dir_enumeration_cwd_override",
                                     test_fs_dir_enumeration_cwd_override },
  { "fs_unique_ids",                 test_fs_unique_ids },
  { "fs_non_ascii_names",            test_fs_non_ascii_names },
  { "io_fopen_results",              test_io_fopen_results },
  { "io_output_file",                test_io_output_file },
  { "io_read_line",                  test_io_read_line },
  { "io_read_line_all_blanks",       test_io_read_line_all_blanks },
  { "io_source_bom",                 test_io_source_bom },
  { "io_delete_file",                test_io_delete_file },
  { "io_delete_missing_file",        test_io_delete_missing_file },
  { "io_file_size_missing",          test_io_file_size_missing },
  { "temp_file_round_trip",          test_temp_file_round_trip },
  { "mmap_page_size",                test_mmap_page_size },
  { "mmap_input_file",               test_mmap_input_file },
  { "mmap_region_growth",            test_mmap_region_growth },
  { "mmap_seek_alignment",           test_mmap_seek_alignment },
  { "time_timer",                    test_time_timer },
  { "time_display",                  test_time_display },
  { "time_cpu_limit",                test_time_cpu_limit },
  { "enc_utf8_decode",               test_enc_utf8_decode },
  { "enc_ucn_to_utf16",              test_enc_ucn_to_utf16 },
  { "enc_unicode_to_utf8",           test_enc_unicode_to_utf8 },
  { "enc_win32_wide_bmp",            test_enc_win32_wide_bmp },
  { "enc_win32_wide_non_bmp",        test_enc_win32_wide_non_bmp },
  { "search_path_lists",             test_search_path_lists },
  { "search_path_primary_push_pop",  test_search_path_primary_push_pop },
  { "search_path_duplicates",        test_search_path_duplicates },
  { "search_path_default",           test_search_path_default },
  { "misc_crc32",                    test_misc_crc32 },
  { "misc_smemcmp",                  test_misc_smemcmp },
  { "misc_terminal_not_tty",         test_misc_terminal_not_tty },
  { NULL,                            NULL }
};


static void init_front_end(void)
/*
Initialize the front end as cfe_main does, up to (but not including) the
processing of a translation unit.  The "primary source file" is an empty
file in the scratch directory.
*/
{
  static char program_name[] = "host_envir_test";
  static char source_name[] = "primary.c";
  char        *fe_argv[3];

  os_write_string(source_name, "");
  fe_argv[0] = program_name;
  fe_argv[1] = source_name;
  fe_argv[2] = NULL;
  f_error = default_error_output_file();
#if DEBUG
  f_debug = f_error;
#endif /* DEBUG */
  fe_early_init();
  proc_command_line(2, fe_argv);
  fe_one_time_init();
  /* Do the part of the translation unit initialization (as done by
     process_translation_unit) that precedes opening the source file, so
     that the routines are tested in the state they are used in during a
     compilation (e.g., diagnostics can be issued). */
  trans_unit_init();
  is_primary_translation_unit = TRUE;
  trans_unit_file_name = primary_source_file_name;
  fe_init_part_1();
}  /* init_front_end */


static void abort_handler(ARG_UNUSED int signal_number)
/*
Handle SIGABRT (raised, e.g., by an internal error) by exiting with a failure
status, so that CTest reports an ordinary failure (which can be expected with
WILL_FAIL) rather than a crash.
*/
{
  _exit(EXIT_FAILURE);
}  /* abort_handler */


int main(int argc, char *argv[])
/*
Run the test case named by argv[1] (or list the cases with --list).
*/
{
  int               status = EXIT_FAILURE;
  const a_test_case *tc = NULL;

  if (argc == 2 && strcmp(argv[1], "--list") == 0) {
    for (tc = test_cases; tc->name != NULL; tc++) printf("%s\n", tc->name);
    status = EXIT_SUCCESS;
  } else if (argc != 2) {
    fprintf(stderr, "usage: %s <case> | --list\n", argv[0]);
  } else {
    for (tc = test_cases; tc->name != NULL; tc++) {
      if (strcmp(tc->name, argv[1]) == 0) break;
    }  /* for */
    if (tc->name == NULL) {
      fprintf(stderr, "%s: unknown case \"%s\"\n", argv[0], argv[1]);
    } else {
#if EDG_WIN32 && defined(_DEBUG)
      /* Report debug CRT assertions and errors on stderr rather than in a
         dialog box, which would hang an unattended run. */
      (void)_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
      (void)_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
      (void)_CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
      (void)_CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
#endif /* EDG_WIN32 && defined(_DEBUG) */
      os_getcwd(scratch_dir);
      init_front_end();
      (void)signal(SIGABRT, abort_handler);
      tc->func();
      if (num_failures != 0) {
        fprintf(stderr, "%s: %d check(s) FAILED\n", tc->name, num_failures);
        status = EXIT_FAILURE;
      } else if (case_skipped) {
        status = SKIP_STATUS;
      } else {
        fprintf(stderr, "%s: passed\n", tc->name);
        status = EXIT_SUCCESS;
      }  /* if */
    }  /* if */
  }  /* if */
  /* Flush explicitly, since exit handlers registered by the front end may
     not run in the order expected. */
  (void)fflush(stdout);
  (void)fflush(stderr);
  return status;
}  /* main */
