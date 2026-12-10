//type:fn
//options_all:--c++cli
ref class I {
public:
  I(const I%);
};
ref class E {
  bool MoveNext();
  property I Current {
    I get();
    void set(I);
  }
};
ref class C {
  E^ GetEnumerator();
};
int main() { 
  C c;
  for each (I i in c);
}
