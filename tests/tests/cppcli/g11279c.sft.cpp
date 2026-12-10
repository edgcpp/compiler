//remark:C++/CLI types and sizeof
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct SI {
};

unsigned f(SI ^p) {
  int x[__alignof(p)];
  return __alignof(p);
}

extern "C" int printf(char const*, ...);

int main() {
  printf("%d\n", f((SI^)nullptr));
}

