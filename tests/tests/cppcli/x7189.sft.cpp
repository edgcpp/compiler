//type:fp
//options_all:--cppcli
// CLI arrays
void f(System::Array ^h);

void g(cli::array<int, 2> ^h) {
 f(h);
}
