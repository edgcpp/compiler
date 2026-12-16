//type:fp
//options_all:--cppcli
// EDGcpfe/12016
// Destructor calls on ref classes.
ref class Foo {
public:
   Foo();
   ~Foo();
};

int main() {
   Foo^ tmp = gcnew Foo;
   tmp->~Foo();
}
