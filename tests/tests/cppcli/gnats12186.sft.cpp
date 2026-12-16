//type:fp
//options:--cppcli:--microsoft_version 1600;fn
void f1() { __try {} __finally {} } // MS: Okay
void f2() { __try {}   finally {} } // C++/CLI only
void f3() {   try {} __finally {} } // MS: Error
void f4() {   try {}   finally {} } // C++/CLI only
