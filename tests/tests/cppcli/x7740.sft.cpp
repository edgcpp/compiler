//type:fp
//options_all:--cppcli 
// EDGcpfe/12327
int main() {
  System::String ^h = "abc" + 1;  // Okay
}
