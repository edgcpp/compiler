//type:fp
//options_all:--cppcli
// Default indexed properties
ref struct S1 {
 property int default[double] {
   int get(double);
   void set(double, int);
 }
};

void f(S1 ^p) {
 (*p)[2.0] += 1;
}
