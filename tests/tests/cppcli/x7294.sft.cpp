//type:fp
//options_all:--cppcli
// safe_cast
struct X { };                          
ref class A {                          
public:
 operator X%();                         
};                   
int main() {                       
 A ^h = nullptr;
 safe_cast<X%>(*h);  // Okay      
}           
