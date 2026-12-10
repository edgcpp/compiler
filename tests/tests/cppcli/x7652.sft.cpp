//type:fp
//options_all:--cppcli
// static_cast from handle-to-X to interior-ptr-to-X is allowed
value struct V {};
int main() {
  V^ h = gcnew V;
  interior_ptr<V> ip = (interior_ptr<V>)(h);
  ip = static_cast<interior_ptr<V>>(h);
}

