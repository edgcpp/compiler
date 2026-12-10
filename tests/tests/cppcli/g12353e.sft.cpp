//remark:C++/CLI and implicit __clrcall conventions
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be


using namespace System;
ref struct B{
   delegate void DEL1(int,String^);
};

ref struct C{
   delegate void DEL1(int);
};

void func1(int,String^) {}
void func2(int) {}


        struct false_type
        {
        	char _[1];
        };
        struct true_type
        {
        	char _[2];
        };


        template<typename From,typename To>
         struct is_user_convertible_helper
        {
        private:
            template<typename T> static true_type  check( bool, T );
            template<typename T> static false_type check( bool, ... );
    
            static typename From%  CreateFrom();
        public:
            static const bool value = sizeof(check<To>(true,CreateFrom())) == sizeof( true_type );
        };
         
         
    template<typename From, typename To>
     struct is_convertible
    {
        static const bool value =
            is_user_convertible_helper<From,To>::value ;
            
    };

   
  template<class T>
   struct DelegateType
{
  static const bool valDelB = is_convertible<T,B::DEL1^>::value;
  static const bool valDelC = is_convertible<T,C::DEL1^>::value;
};


template<class A>
ref struct R{
 typedef typename A::DEL1 del1;
 typedef B::DEL1 del2;
 del1^ d1;
 del2^ d2;

 void init()
 {
   
   func1hook<DelegateType<del1^>::valDelB>::hook(d1,d2);
   
}
void call(){
    String^ s = "test";
    d1(0,s);
    d2(1,s);
}
 
  template<bool T>
  ref struct func1hook{
   static void hook(del1^%,del2^%){}
};
  template<>
  ref struct func1hook<true>
 {
  static void hook(del1^% d1,del2^% d2){

   d1  = gcnew del1(&func1);
   d2 = gcnew del2(&func1);
 }

 };

};






int main()
{

  R<B>^ r = gcnew R<B>();
  r->init();
  r->call();

} 
