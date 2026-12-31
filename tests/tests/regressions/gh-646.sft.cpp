//type:fn
//options:--c++17 --trigraphs -DTRIGRAPHS:--c++17 --no_trigraphs --multibyte_chars
//remark: SIMD scanning of source lines, block comments, and runs of spaces

// The lexer skips runs of ordinary characters in source lines, the text of
// block comments, and runs of spaces 16 bytes at a time.  The diagnostics
// below (nested comment starts, disabled trigraphs, and undeclared names
// after runs of various lengths) check that the scans stop at the right
// characters, and the static assertions check the text that was scanned.
// The second set of options enables multibyte characters, which makes the
// comment scan stop at each non-ASCII character.  It also disables trigraphs
// explicitly, since some configurations enable them by default.

/* 1 /* nested comment start after a short run */
/* 22222222222222222222 /* nested comment start after a run of 20 */
/* 4444444444444444444444444444444444444444 /* after a run of 40 */
/** asterisks *** at ** several * offsets ***** in a comment *** **/
/*
 * A multiline comment with an asterisk at the start of each line, some
 * non-ASCII text (é, ∑), and lines of various lengths.
 *                                                             *
 */
#define S(x) #x
static_assert(sizeof(S(a b)) == 4, "");
static_assert(sizeof(S(a                b)) == 4, "");
static_assert(sizeof(S(  a  /* comment */  b  )) == 4, "");
static_assert(sizeof("0123456789012345678901234567890123456789") == 41, "");
static_assert(sizeof("01234567890123456789012345678901234567?") == 40, "");
#ifdef TRIGRAPHS
static_assert(sizeof("0123456789012345678901234567??=") == 30, "");
#else
static_assert(sizeof("0123456789012345678901234567??=") == 32, "");
#endif
int a1 = undeclared_1;
int a2 =                 undeclared_2;
int a3 = 0 + 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9 + 10 + 11 + undeclared_3;
int a4 = 0; /* 012345678901234567890123456789 */ int a5 = undeclared_4;
                                                     int a6 = undeclared_5;
#define LONG_MACRO 0 + 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9 + 10 + 11 + 12 + \
                   undeclared_6
int a7 = LONG_MACRO;
int a8 = 1 ? 2 : 3;  // A question mark that does not begin a trigraph.
