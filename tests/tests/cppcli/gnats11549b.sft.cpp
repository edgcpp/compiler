//type:fn
//options_all:--c++cli
ref class C : System::Collections::IEnumerable {
public:
  virtual System::Collections::IEnumerator^ GetEnumerator() {
    return __nullptr;
  }
};
ref class C1 : System::Collections::IEnumerable {
public:
  int^ GetEnumerator() {
    return 0;
  }
};
ref class C2 {
  int^ GetEnumerator() {
    return 0;
  }
};
int main() { 
  C c;
  C1 c1;
  C2 ^c2;
  for each (void i in c);
  for each (System::Object i in c1);
  for each (System::Object ^i in c2);
}
