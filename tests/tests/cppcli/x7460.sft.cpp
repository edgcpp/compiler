//type:fn
//options_all:--cppcli
ref class I {};
ref class E {
public:
  bool MoveNext();
  static property I^ Current;
};
ref class C {
public:
  E^ GetEnumerator();
};
int main() { 
  C c;
  for each (I^ i in c);
}
