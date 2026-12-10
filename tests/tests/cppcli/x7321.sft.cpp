//type:cn
//options_all:--cppcli
// dynamic_cast on handles
typedef x error_type;
ref class A {};
int main() {
  A ^h = nullptr;
  dynamic_cast<error_type>(h);
  error_type error_var;
  dynamic_cast<A ^>(error_var);
}
