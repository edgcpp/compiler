//type:fp
//options_all:--cppcli
// Operator synthesis, delegates
delegate void D(int);
int main() {                                                                    
  D ^d = nullptr;
  d += d;
}
