//type:fp
//options_all:--cppcli
// EDGcpfe/12253
ref class A {
public:
 property int default[int] {
   int get(int p) {
     return 0;
   }
 }
};
ref class B : public A { };
int main() {
 B ^h = gcnew B;
 int i = h[1];
}
