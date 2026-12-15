//type:rp
//remark:Zero-initialization after a statement is redone by a backward goto
//options:--c++20:--c++20 --no_exceptions

// An automatic variable whose zero-initialization follows an executable
// statement must be zeroed again each time a backward goto reaches its
// declaration.  For a class with a destructor, the generated C zeroed the
// variable at the top of its block instead, so the goto skipped it.

struct D {
  unsigned char data[64];
  ~D() {}
};
struct S {
  unsigned char data[64];
};

void g() {}

// Value-initialization of a class with a destructor.
int braced_dtor(int n) {
  int sum = 0;
again:
  g();
  D w = D{};
  sum += w.data[3];
  w.data[3] = 1;
  if (--n > 0) goto again;
  return sum;
}

int parens_dtor(int n) {
  int sum = 0;
again:
  g();
  D w = D();
  sum += w.data[3];
  w.data[3] = 1;
  if (--n > 0) goto again;
  return sum;
}

// A partial initializer: the omitted elements are zeroed and the given one
// is kept.
int partial_dtor(int n) {
  int sum = 0;
again:
  g();
  D w = {{1}};
  sum += w.data[0] * 10 + w.data[3];
  w.data[0] = 7;
  w.data[3] = 1;
  if (--n > 0) goto again;
  return sum;
}

// An array of a class with a destructor.
int array_dtor(int n) {
  int sum = 0;
again:
  g();
  D a[2] = {};
  sum += a[1].data[3];
  a[1].data[3] = 1;
  if (--n > 0) goto again;
  return sum;
}

// A plain aggregate (already handled correctly; kept for comparison).
int braced_plain(int n) {
  int sum = 0;
again:
  g();
  S w = S{};
  sum += w.data[3];
  w.data[3] = 1;
  if (--n > 0) goto again;
  return sum;
}

int parens_plain(int n) {
  int sum = 0;
again:
  g();
  S w = S();
  sum += w.data[3];
  w.data[3] = 1;
  if (--n > 0) goto again;
  return sum;
}

// A loop body: the block is entered again on each iteration.
int loop(int n) {
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    g();
    D w = D{};
    D v = D();
    S s = S{};
    sum += w.data[3] + v.data[3] + s.data[3];
    w.data[3] = v.data[3] = s.data[3] = 1;
  }
  return sum;
}

int main() {
  volatile int three = 3;
  return !(braced_dtor(three) == 0 && parens_dtor(three) == 0 &&
           partial_dtor(three) == 30 && array_dtor(three) == 0 &&
           braced_plain(three) == 0 &&
           parens_plain(three) == 0 && loop(three) == 0);
}
