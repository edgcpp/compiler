//remark:C++/CLI attributes on delegates
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
[System::AttributeUsage( AttributeTargets::All, AllowMultiple=true)]
ref class Attr : public Attribute {
  public:
    Attr(Object^ o) : m_o(o){};
    Attr() : m_o(nullptr) {};
    Object^ m_o;
};

[Attr(2)] delegate int X();


