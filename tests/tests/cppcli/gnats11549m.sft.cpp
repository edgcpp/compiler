//type:fp
//options_all:--c++cli
ref class I {};
ref class E {
public:
  bool MoveNext();
  property I^ Current;
  property I^ Current [int] {
    I^ get(int);
  }
};
ref class C {
public:
  E^ GetEnumerator();
};
int main() { 
  C c;
  for each (I^ i in c);
}
