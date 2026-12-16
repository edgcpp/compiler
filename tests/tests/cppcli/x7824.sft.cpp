//type:fp
//options_all:--cppcli
// EDGcpfe/12253
interface class A {
public:
 property int default[int] {
   virtual int get(int p);
 }
};
interface class B : public A {
};
void f(B ^h) {
 int i = h[1];
}
