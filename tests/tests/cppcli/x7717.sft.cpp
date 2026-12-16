//type:fp
//options_all:--cppcli
// Overloading versus built-in operator on handle equality
using namespace System;
ref class G {
  static bool operator==(G ^ pG, int i);
  static bool operator!=(G ^ pG, int i) {
    return !(pG == i);
  }
};
