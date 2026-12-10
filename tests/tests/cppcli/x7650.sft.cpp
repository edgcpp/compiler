//type:fn
//options_all:--cppcli --parse -tused
// CLI array subscripting in constant expression
int main() {
  array<int> ^h = gcnew array<int>(10);
  switch (1) {
    case h[1]:;
  }
}
