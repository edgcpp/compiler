//type:fp
//options_all:--cppcli
// Handle to interface can be converted to System::Object^
interface class I {};
int main() {
  I ^h = nullptr;
  System::Object ^h2 = h;
}

