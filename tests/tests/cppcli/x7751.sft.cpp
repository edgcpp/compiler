//type:fn
//options_all:--cppcli
// for-each using previously-declared variable as iterator
// EDGcpfe/12142
ref class I {
public:
  I();
  I(const I%);
};
ref class B {
public:
  bool MoveNext();
  property I Current {
    I get();
    void set(I);
  }
};
ref class E : B {
public:
  property I Current {
    I get();
  }
};
ref class C {
public:
  E^ GetEnumerator();
};
int main() { 
  C c;
  I i;
  for each (i in c);
}
