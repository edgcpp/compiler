//type:fp
//options_all:--cppcli
// Boxing: % operator boxes value class operand
value class A { };
int main() {
  A a;
  A ^h = %a;
}
