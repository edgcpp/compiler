//type:fp
//options_all:--cppcli
// Static properties
ref struct S1 {
 static property int p1 {
   int get();
   void set(int);
 }
};

int main() {
  S1 ^h = nullptr;
  h->p1 = 1;
  int i = h->p1;
  (*h).p1 = 1;
  i = (*h).p1;
  S1::p1 = 1;
  i = S1::p1;
}

