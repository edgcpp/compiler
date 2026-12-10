//type:fp
//options_all:--cppcli
// reinterpret_cast from handle to interior_ptr is allowed
ref class A {};
int main() {
  A ^h = gcnew A;
  reinterpret_cast<interior_ptr<char>>(h);
}

