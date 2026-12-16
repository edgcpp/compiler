//type:fp
//options_all:--cppcli
// Indexed properties
ref struct S1 {
 property int p1[int, double] {
   int get(int, double);
   void set(int, double, int);
 }
};

void f(S1 ^p) {
 p->p1[1, 2.0] += 1;
}
