//type:fp
//options_all:--cppcli
// EDGcpfe/12371
// Conversion from CLI array to IEnumerable<T>
using namespace System::Collections::Generic;
int main() {
  cli::array<int>^ f = nullptr;
  IEnumerable<int>^ e = f;
}
