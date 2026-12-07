//type:fn
//remark:Column of a comment after a line with more multibyte characters
// The logical column of a position in a line with multibyte characters was
// computed with a count of multibyte characters saved at the start of the
// last token, even when that token was on an earlier line.  The count then
// selected entries left over from the earlier line, so the caret for the
// comment at the end of the file (whose position is computed when its line
// ends) was placed two columns too far left.
int ééé = 1; /* éé */
/* é */      /* é
