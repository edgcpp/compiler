//type:fp
//options_all:--cppcli
// Generic member selection
generic <typename T> ref class A {
        void f(T t);
};

generic <typename T> void A<T>::f(T t) {
        t->ToString();
}
