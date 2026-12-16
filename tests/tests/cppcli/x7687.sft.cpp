//type:fp
//options_all:--cppcli
// Conversion function can be used in passing param array directly
value class A {
public:
 operator array<int> ^();
//  operator int();
};
void f(...array<int> ^);
int main() {
 A ^h = gcnew A;
 f(*h);
}
