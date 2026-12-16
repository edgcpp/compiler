//type:fp
//options_all:--cppcli --c++11 --parse
// EDGcpfe/12661
template <typename T> ref class A {
public:
  property T ^m_prop;
  template <class U> auto f(U ^p) -> decltype(m_prop=p) { return m_prop=p; }
};
int main() {
  A<int> ^h = gcnew A<int>();
  int ^p = gcnew int(1);
  h->f(p);
}

