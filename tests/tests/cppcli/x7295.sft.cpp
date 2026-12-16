//type:cn
//options_all:--cppcli
// safe_cast
struct A { };                          
int main() {                       
 safe_cast<A>(1);  // Error
 A a;
 safe_cast<int>(a);  // Error
}           
