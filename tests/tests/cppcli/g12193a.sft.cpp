//remark:C++/CLI allows nesting a managed class in a std class, but not v.v.
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

class X {
public:
  ref class Y {};

};

int main()
{
}
