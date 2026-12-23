//type:rp
//options:--c++11 --g++ --gnu_version=150000:--c++20 --g++ --gnu_version=150000:--c++17 --clang_version 210000
//remark:A thread_local variable initialized by a statement expression
// Like gh-819.sft.cpp, for local variables with thread storage duration.
int evaluations;
void h() { ++evaluations; }

struct S {
  int v;
  S(int i) : v(i) {}
  S(const S &s) : v(s.v) {}
};
S g(3);
bool yes = true;

int function() {
  thread_local S s = ({ h(); S(3); });
  return s.v;
}
inline int inline_function() {
  thread_local S s = ({ h(); g; });
  return s.v;
}
template<class T> int function_template() {
  thread_local T s = ({ h(); T(3); });
  return s.v;
}
inline int conditional() {
  thread_local S s = ({ h(); yes ? g : S(9); });
  return s.v;
}

int main() {
  for (int i = 0; i < 2; ++i) {
    if (function() != 3) return 1;
    if (inline_function() != 3) return 2;
    if (function_template<S>() != 3) return 3;
    if (conditional() != 3) return 4;
  }
  return evaluations == 4 ? 0 : 5;
}
