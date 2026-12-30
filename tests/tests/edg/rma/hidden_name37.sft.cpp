//options_all:-r -x -tused --disable-expensive-check=checking_pragmas
//options: --strict;cp

namespace N {
  template<class T> void swap(T&, T&) { }
  struct list {
    int data;
    void swap(list& that) { N::swap(this->data, that.data); }
  };
}

