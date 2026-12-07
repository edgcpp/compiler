//type:fp
//options:--c++20
//remark: Reuse of constexpr storage stack blocks after the stack is rewound

// Each frame of rec has a 1000-byte local array, which is allocated on the
// constexpr storage stack (it is below the size limit for separate
// allocations), so deep calls make the stack grow by several blocks, and the
// stack is rewound when they return.  The blocks are then reused when the
// stack grows again; each frame checks that its own data is intact after the
// deeper calls.

constexpr int rec(int n, int fail_at, int &count) {
  char buf[1000];
  buf[0] = (char)(n % 100);
  buf[999] = (char)(n % 7);
  ++count;
  int sum = 0;
  if (n == fail_at) sum = 1 / (n - fail_at);  // Not a constant expression.
  if (n > 0) sum += rec(n - 1, fail_at, count);
  return sum + (buf[0] == (char)(n % 100) && buf[999] == (char)(n % 7));
}

constexpr int loop(int iters) {
  int count = 0, total = 0;
  for (int i = 0; i < iters; ++i) {
    // Alternate the depth, so that the stack is rewound to different places.
    total += rec(i % 2 == 0 ? 200 : 90, -1, count);
  }
  return total == count ? total : -1;
}

static_assert(loop(10) == 5 * 201 + 5 * 91);

// A lifetime-extended temporary must survive the growth of the stack after
// it.
struct Big {
  char data[1000];
  int value;
};

constexpr bool use_ref(int depth) {
  int count = 0;
  const Big &b = Big{{}, 42};
  int r = rec(depth, -1, count);
  return b.value == 42 && r == depth + 1 && loop(4) == 2 * 201 + 2 * 91;
}

static_assert(use_ref(150));

// The initializer of v is not a constant expression (it divides by zero at
// the end of the recursion), so v is initialized at run time.  The attempt
// to evaluate the initializer at compile time is abandoned after the stack
// has grown, and the stack is released without being rewound.  Its blocks
// are then reused.
constexpr int fails() {
  int count = 0;
  return rec(200, 0, count);
}

int v = fails();

static_assert(loop(10) == 5 * 201 + 5 * 91);
