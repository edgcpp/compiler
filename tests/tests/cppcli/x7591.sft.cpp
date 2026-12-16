//type:fp
//options_all:--cppcli
// EDGcpfe/11922
using namespace System;

public ref class MyString
{
String ^m_str;
public:
MyString( String^ str ) { m_str = dynamic_cast<String^>(str->Clone()); }

static bool operator ==( MyString^ left, MyString^ right ) // note const MyString& is illegal
{
  return left->m_str->Equals(right->m_str);
}

static operator MyString^ ( String^ str )
{
  return gcnew MyString(str);
}
};

int main()
{
MyString ^str1 =  gcnew MyString( "Hello" );
MyString ^str2 =  gcnew MyString( "Hello" );

str1 == str2;
}
