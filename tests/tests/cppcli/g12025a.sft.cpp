//remark:C++/CLI conversion functions
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
ref class R;

ref class I1
{
        public:
         operator int()
         {
                return 0;
         }

         operator String^()
         {
                 return "pass";
         }
};

ref class I2 : I1
{
        public:
                static operator I2^(int val)
                {
                        I2^ obj; // cant do = gcnew R
                        return obj;
                }
};

ref class R : I2
{
        public:
                R(){}
                R(R%){}
                virtual operator int()
                {
                        return 1;
                }

                virtual operator String^()
                {
                        return "fail";
                }
};

int main()
{
        int nret = 0;
        I2^ obj = gcnew R;
        nret =  nret + obj;
        String^ str = obj;

        Console::WriteLine("Return Value {0}",nret);
        return nret;
}
