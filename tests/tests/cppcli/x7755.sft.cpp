//type:fn
//options_all:--cppcli
// for-each with property as iterator
/****************************************************************************
*  Copyright (C) Microsoft Corp 2003.  All rights reserved.
*  Author: Andrew Rich (ARich)
*  Date created: 10.12.2004
*  Description: foreach using property as iterator store
*
*****************************************************************************/
//test.cpp (negative)

using namespace System;

ref class R{
  property int i[int] {
    int get(int) { return 0; }
    void set(int, int) {}
  }

public:
  int Test(){
    array<int>^ a = gcnew array<int>{4, 5, 6};
    int total=0;
    for each( i in a ){
      total += i;
    }
    return total;
  }
};

int main(){
  R r;
  return r.Test() - 15;
}
