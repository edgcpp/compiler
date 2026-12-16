//type:fp
//options_all:--cppcli
void f() {
  char c = 0;

  for each (char c in "abc");
  for each (char c in "abc") {}

  for each (char c in "abc")   for each (char c in "abc");
  for each (char c in "abc") { for each (char c in "abc"); }

  for each (char c in "abc")   for (char c = 0;;);
  for each (char c in "abc") { for (char c = 0;;); }

  for (char c = 0;;)   for each (char c in "abc");
  for (char c = 0;;) { for each (char c in "abc"); }

  for each (char c in "abc") { { char c = 0; } }
}
