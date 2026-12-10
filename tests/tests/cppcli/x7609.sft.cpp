//type:fp
//options_all:--cppcli
// Indirection on value class with corresp type produces fundamental type
int main() {
 System::Int32 ^h = gcnew System::Int32(1);
 int %r = *h;
}
