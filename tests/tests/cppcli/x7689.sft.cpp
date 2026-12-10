//type:fn
//options_all:--cppcli
// Conversion function can be used in passing param array directly
// But it's not tried if there are multiple arguments for the param array.
value class A {
public:
 operator array<int> ^();
//  operator int();
};
void f(...array<int> ^);
int main() {
 A ^h = gcnew A;
 (f)(*h, 1);
}
