//remark:C++/CLI properties with tracking reference type
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template<class T, int size>
[System::Runtime::CompilerServices::UnsafeValueType]

public value struct inline_array {
internal:
      literal int sizeInBytes = sizeof(T) * size;
      T dummy_item;
public:
      property T% default[int] {
              T% get(int index) { return *((&dummy_item)+index); }
              void set(int index, T% value) { *((&dummy_item)+index) = value;
	}
      }
      static operator interior_ptr<T>( inline_array<T,size>% ia ) {
              return &ia.dummy_item;
      }
};
