//type:fp
//options_all:--cppcli --parse -tused
// (not) CLI array subscripting, dependent case
int arr[10];
template <class T> void f(T p) {
  arr[p] = 1;
}
int main() {
  f(1);
}
