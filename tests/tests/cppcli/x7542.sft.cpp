//type:fp
//options_all:--cppcli
int main() {
  System::String ^s = 1 ? (System::String ^)"abc" : "123";
  (System::String ^)"abc" == "123";
}
