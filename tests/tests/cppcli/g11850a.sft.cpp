//remark:C++/CLI type constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

public ref class R {
public:
        enum class E {one, two};
};

generic <class T> where  T:R::E 
public ref class GR {};

