//type:fp
//options_all:--cppcli
/****************************************************************************
*  Copyright (C) Microsoft Corp 2003.  All rights reserved.
*  Author: Andrew Rich (ARich)
*  Date created: 10.11.2004
*  Description:regression test for VSW:365957
*    (using class members as for each iterators)
*
*****************************************************************************/
int g_total;

ref class MyClass {
public:
  static int i;
  int j;

  void Foo() {
    array<int>^ x = {1, 2, 3};
    for each (i in x) {
      g_total+=i;
    }

    for each (j in x) {
      g_total+=j;
    }
  }

  static void sFoo(){
    array<int>^ x = {4, 3, 1, 6, 6};
    for each (i in x) {
      g_total+=i;
    }
  }
};

int main(){
  g_total = 0;
  MyClass m;
  m.Foo();         // g_total = 1 + 2 + 3 + 1 + 2 + 3 = 12
  MyClass::sFoo(); // g_total = 12 + 4 + 3 + 1 + 6 + 6 = 32
  return g_total - 32;
}
