//type:fp
//options_all:--cppcli
// Operator synthesis
ref class A {                                                                   
public:                                                                         
 A^ operator+(int);                                                            
};                                                                              
int main() {                                                                    
 A ^a = nullptr;                                                               
 a += 1;                                                                       
}         
