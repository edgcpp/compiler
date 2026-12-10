//type:fp
//options_all:--cppcli
// Overloading on handles
// Surrogate functions
typedef void (*PF)();
ref class A {
public:
 operator PF();
 A(const A%);
 A();
};
int main() {
 A ^h = nullptr;
 h();  // Okay
 (*h)();  // Okay
}
