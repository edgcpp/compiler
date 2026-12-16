//type:fp
//options_all:--cppcli
// safe_cast
void f();
void f(int);
int main() {                       
 safe_cast<void (*)()>(f);  // Okay
}          

