//type:fp
//options_all:--cppcli
// Operator synthesis
ref class A {                                                                   
};                                                                              
A^ operator+(A^, int);                                                          
int main() {                                                                    
 A ^a = nullptr;                                                               
 a += 1;                                                                       
}       
