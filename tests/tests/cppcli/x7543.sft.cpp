//type:fp
//options_all:--cppcli
// Conversion of interior_ptr to pin_ptr is okay.
void f(array<int> ^arr) {
  pin_ptr<int> x = &arr[0];
}

