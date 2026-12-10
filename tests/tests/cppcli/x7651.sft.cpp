//type:fn
//options_all:--cppcli --parse -tused
// CLI array subscripting in template-dependent constant expression
template<class T> void f(T p) {
  array<int> ^h = gcnew array<int>(10);
  switch (1) {
    case h[p]:;
  }
}
int main() {
  f(1);
}

