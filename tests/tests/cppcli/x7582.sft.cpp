//type:fn
//options_all:--cppcli
// EDGcpfe/11908
value struct T { 
  T(int i) : n(i) { } 
  int n; 
}; 
int main() { 
  ((T)(1000));
} 
