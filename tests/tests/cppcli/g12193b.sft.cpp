//remark:C++/CLI allows nesting a managed class in a std class, but not v.v.
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

using namespace System;

ref class X {
public:
  class Y {};

};

int main()
{
}
