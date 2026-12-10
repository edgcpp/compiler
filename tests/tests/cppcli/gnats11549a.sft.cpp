//type:fp
//options_all:--c++cli
ref class C : System::Collections::IEnumerable {
public:
  virtual System::Collections::IEnumerator^ GetEnumerator() {
    return __nullptr;
  }
};
int main() { 
  C c;
  C ^c1;
  for each (System::Object ^i in c);
  for each (System::Object ^i in c1);
}
