/* Created on 09/19/11. */
/* GNATS entry EDGcpfe/12182. */
//options_all:--cppcli
//type:fp
using namespace System;
[attribute(AttributeTargets::All, AllowMultiple=true)]
public ref class Attr {
  public:
    Attr(Int32 i): ai(i) {};
    Int32 ai;
};
generic <class T>
[class:Attr(0)] public ref class GR {};
