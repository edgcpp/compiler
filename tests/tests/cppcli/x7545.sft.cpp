//type:fp
//options_all:--cppcli
// Operator overloading: lookup in class of second operand
ref class A {
public:
 static int operator+(int, A^); 
};
int main() {
 A ^h = gcnew A;
 1 + h;
}
