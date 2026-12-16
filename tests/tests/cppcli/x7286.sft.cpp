//type:cn
//options_all:--cppcli
// Operator synthesis
ref class A {                                                                   
};                                                                              
A^ operator+=(A^, void *);                                                      
int main() {                                                                    
 A ^a = nullptr;                                                               
 a += 1;  // Error                                                             
}
