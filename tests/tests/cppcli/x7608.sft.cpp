//type:fp
//options_all:--cppcli
// Indirection operator to value class with corresp produces fundamental type
int main() {
 System::Int32 ^h = gcnew System::Int32();
 *h + 1;
 *h + *h;
}
