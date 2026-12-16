//type:cn
//options_all:--cppcli
// Operator synthesis
extern "C" int printf(const char *, ...);                                       
ref class A {                                                                   
};                                                                              
int main() {                                                                    
 A ^a = nullptr;                                                               
 *a += 1;  // error
}
