//type:fn
//options_all:--cppcli 
// dynamic_cast to generic type that could be value type is an error.
using namespace System;


public ref struct V {
       generic<class T> 
       void foo()
       {
               T p = (T)System::Activator::CreateInstance( T::typeid );
               System::Object^ o = p;
               p = dynamic_cast<T>(o);
       }
};

int main()
{
       V^ v = gcnew V();
       v->foo<V^>();
}
