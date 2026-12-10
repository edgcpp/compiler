//type:fp
//options_all:--cppcli
// EDGcpfe/11698
   ref struct a {
     int f();
   };
   ref struct b: a {
     int f() {
       return __super::f();    // #1
     }
   };
