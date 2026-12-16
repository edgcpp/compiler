//type:fp
//options_all:--cppcli
// EDGcpfe/12045
// Conversions on CLI array subscripting
ref class A {
public:
 static operator array<int> ^(A ^);
};
int main() {
 A ^h = gcnew A;
 h[1] = 1;  // Okay MSVC
}
