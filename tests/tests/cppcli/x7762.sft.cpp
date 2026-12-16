//type:fp
//options_all:--cppcli
ref struct A {
 void f() {
   int j = 0;
   int &i = j;
   int a[5];
   for each (i in a) {}
 }
};
