//remark:C++/CLI managed classes and template template parameters
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
ref class a
{
        public:
                int  m;
};

template<class a>
ref class b
{
        public:
                a    m;
};

template<template<class a> class b>
ref class c
{
        public:
                b<::a> m;
};

template<template<template<class a> class b> class c>
ref class d
{
        public:
                c<::b> m;
};

int main()
{
  d<c> m;
  m.m.m.m.m = 0;
  Console::WriteLine("Return Value {0}",m.m.m.m.m);
  return m.m.m.m.m;
}
