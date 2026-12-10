//type:fn
//options_all:--c++cli
ref class I {
public:
  I();
  // I(const I%);
  bool operator=(const I%);
};
ref class E {
public:
  bool MoveNext();
  property I Current;
};
ref class C {
public:
  E^ GetEnumerator();
};
int main() { 
  C c;
  for each (I i in c);
}
