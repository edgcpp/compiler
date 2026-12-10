//type:fp
//options_all:--cppcli
// EDGcpfe/11698
// Hide-by-sig lookup and __super.
ref struct x {
  char * f(int);
};
   ref struct a : x {
     int f();
   };
   ref struct b: a {
     char * f() {
       return __super::f(1);    // #1
     }
   };
