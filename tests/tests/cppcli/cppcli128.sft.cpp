/* Created on 09/10/11. */
/* GNATS entry EDGcpfe/12144. */
//options_all:--cppcli
//type:fp
template<class T, int size>
[System::Runtime::InteropServices::StructLayout(
      System::Runtime::InteropServices::LayoutKind::Sequential,
      Size=(sizeof(T)*size)
)
]
public value struct inline_array {
      static interior_ptr<T> f( inline_array<T,size>% ia ) {
              return &ia.dummy_item;
      }
};
