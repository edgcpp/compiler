//type:cn
//options_all:--cppcli
// T::typeid
typedef interior_ptr<int> TI;
typedef pin_ptr<int> TP;
int main() {                       
  TI::typeid;
  TP::typeid;
}

