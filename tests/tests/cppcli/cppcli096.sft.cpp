/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//options_all:--cppcli
//type:fn

generic <typename T> where T: value class ref class A {};

int main()
{
	A<System::Nullable<int>> as;
}
