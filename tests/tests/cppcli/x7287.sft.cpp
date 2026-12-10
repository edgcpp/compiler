//type:fp
//options_all:--cppcli
// Operator synthesis
ref class A {                                                                   
public:                                                                         
 A ^operator+(int);                                                            
};                                                                              
A^ operator+=(A^, void *);                                                      
int main() {                                                                    
 A ^a = nullptr;                                                               
 a += 1;  // Okay                                                              
}
