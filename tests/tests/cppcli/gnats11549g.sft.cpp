//type:fp
//options_all:--c++cli
ref class I {
public:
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
  for each (I i in c);
}
