//type:rp
//options:--c++17 --exceptions

// Temporary names for anonymous types and unnamed parameters must remain
// distinct within a function, including nested lambdas and local classes.
// File-scope types must retain their names across function definitions.

struct { int value; } global_value = { 7 };

int first(int)
{
  struct { int value; } outer = { 11 };
  auto lambda = [&outer](int) {
    struct Local {
      static int get(int) {
        struct { int value; } inner = { 13 };
        return inner.value;
      }
    };
    struct { int value; } inner = { 17 };
    return outer.value + inner.value + Local::get(0);
  };
  struct { int value; } after = { 19 };
  return lambda(0) + after.value + global_value.value;
}

int second(int)
{
  struct { int value; } local = { 23 };
  return local.value + global_value.value;
}

int main()
{
  return first(0) != 67 || second(0) != 30;
}
