//type:fp
//options_all:--cppcli
// safe_cast allowed to/from interface even if classes unrelated.
interface class I {};
interface class I2 {};
ref class R {};
value class V {};
int main() {
  I ^h = nullptr;
  safe_cast<I2^>(h);  // Okay
  safe_cast<R ^>(h);  // Okay
  safe_cast<V ^>(h);  // Okay
  I2 ^hi2 = nullptr;
  safe_cast<I ^>(hi2);  // Okay
  R ^hr = nullptr;
  safe_cast<I ^>(hr);  // Okay
  V ^hv = nullptr;
  safe_cast<I ^>(hv);  // Okay
}                

