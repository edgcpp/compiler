//type:fp
//options_all:--cppcli
// cli::safe_cast spelling of safe_cast
namespace N { int safe_cast; }
int main() {
  cli::safe_cast<int>(5);
  N::safe_cast = 1;
  int i = cli::safe_cast<int>(6);
}

