//type:fn
//remark:Column of a comment after a line with as many multibyte characters
// Companion to gh-681.sft.cpp: the count of multibyte characters saved at
// the start of the last token on the earlier line is equal to the number of
// multibyte characters in the line with the comment, which was enough for
// that count to be used.  The caret for the comment at the end of the file
// was placed one column too far left.
const char *s = "éé";
/* é */ /* é
