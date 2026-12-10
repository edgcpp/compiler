/* Created on 12/06/11. */
/* GNATS entry EDGcpfe/12370. */
//type:fp
//options_all:--cppcli 
/*
* Basic test for properties. We should be able to call Base class getter and setter functions
* once hidebysig is implemented
*/
       using namespace System;
       ref struct R{
         property String^ p[int]
         {
                 public:
                       String^ get(int index) {
                                       return "one";
                       }
                       void set(int index, String^ value)
                       {

                       }
         }
       };

       ref struct S: R {
         property int p[String^]
         {
                 public:
                       int get(String^ index) {
                                       return 10;
                       }
         }
       };
       int main()
       {
               S s;
               String^ str = gcnew String("kapil");
               s.p[30] == "one";
               s.p[str] == 10;
               Console::WriteLine("Passed");
               return 0;
       }

