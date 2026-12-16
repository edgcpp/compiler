//type:cn
//options_all:--cppcli
// Operator synthesis
extern "C" int printf(const char *, ...);                                       
ref class A {                                                                   
public:                                                                         
 A %operator+(int) { printf("1\n"); return *this; }                            
};                                                                              
int main() {                                                                    
 A ^a = nullptr;                                                               
 *a += 1;  // error: operator= unavailable                                     
}
