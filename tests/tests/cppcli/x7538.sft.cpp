//type:fp
//options_all:--cppcli --parse
// Generic member selection
ref class B {
public:
int i;
};
generic <typename T>
where T : B
ref class A {
      void f(T t);
};

generic <typename T>
where T : B
void A<T>::f(T t) {
      t->ToString();
      t->i = 1;
}
