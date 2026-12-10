//type:fp
//options_all:--cppcli
// reinterpret_cast allows handle from nullptr (both standard and managed).
ref class R {};
int main() {
  R ^h = reinterpret_cast<R ^>(nullptr);
  h = reinterpret_cast<R ^>(__nullptr);
}
