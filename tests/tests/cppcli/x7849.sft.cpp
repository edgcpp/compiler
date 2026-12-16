//type:fp
//options_all:--cppcli
// EDGcpfe/12577, MS 340700
ref class R
{
public:
  void Bar(int i){}
  void Foo(){
    System::Collections::Generic::IEnumerable<int>^ e;
    for each(auto i in e)
    {
      Bar(i);
    }
  }
};
