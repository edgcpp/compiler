//type:fp
//options_all:--cppcli
// EDGcpfe/12253
interface class A {
public:
 property int default[int] {
   virtual int get(int p);
 }
};
ref class B : public A {
public:
 property int default[int] {
   virtual int get(int p) {
     return 0;
   }
 }
};
int main() {
 B ^h = gcnew B;
 int i = h[1];
}
