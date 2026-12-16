//type:fp
//options_all:--cppcli
// Delegate gcnew
// From http://msdn.microsoft.com/en-us/library/ms177195.aspx
// unbound_delegates_2.cpp
// compile with: /clr
using namespace System;

ref class RefClass {
  String^ _Str;

public:
  RefClass( String^ str ) : _Str( str ) {}
  void Print() { Console::Write( _Str ); }
};

delegate void PrintDelegate( RefClass^ );

int main() {
  PrintDelegate^ d = gcnew PrintDelegate( &RefClass::Print );

  array< RefClass^ >^ a = gcnew array<RefClass^>( 10 );

  for ( int i = 0; i < a->Length; ++i )
     a[i] = gcnew RefClass( i.ToString() );

  for each ( RefClass^ R in a )
     d( R );

  Console::WriteLine();
}
