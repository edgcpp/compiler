//remark:C++/CLI using-declarations in managed class types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

using namespace System;
interface struct I1
{       void f();};
interface struct I2: public I1
{
   void f(int);
  using I1::f;
};


ref class MyClass : public I2
{
public:
       virtual void f(){}        virtual void f(int i){}
};

int main()
{
       I2 ^i2 = gcnew MyClass();
       i2->f();
       return 0;
}
