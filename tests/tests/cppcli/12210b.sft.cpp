//remark:C++/CLI properties and interior_ptrs
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
public value struct V {};
public ref struct R {
  static property interior_ptr<V> Current {
    interior_ptr<V> get() {
      return nullptr;
    }
  }
};
