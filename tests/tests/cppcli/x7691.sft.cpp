//type:fp
//options_all:--cppcli
// Parameter arrays
value class A {
public:
 operator array<int> ^();
//  operator int();
};
void f(...array<int> ^);
int main() {
 A ^h = gcnew A;
 (f)(*h);
}
