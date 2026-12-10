//type:fp
//options_all:--cppcli
// Lvalue-to-rvalue conversion on unboxed value
int main() {
 System::Int32 ^h = gcnew System::Int32(1);
 int j = static_cast<int%>(h); + 1;
}

