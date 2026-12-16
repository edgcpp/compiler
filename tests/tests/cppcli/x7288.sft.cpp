//type:fp
//options_all:--cppcli
// Operator synthesis
extern "C" int printf(const char *, ...);                                       
ref class A {                                                                   
public:                                                                         
 A ^operator+(int) { printf("1\n"); return nullptr; }                          
};                                                                              
A^ operator+=(A^, int) { printf("2\n"); return nullptr; }                       
int main() {                                                                    
 A ^a = nullptr;                                                               
 a += 1;  // prints 2                                                          
}
