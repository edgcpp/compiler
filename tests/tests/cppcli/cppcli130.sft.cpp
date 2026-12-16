/* Created on 09/12/11. */
/* GNATS entry EDGcpfe/11965. */
//options_all:--cppcli
//type:fn
generic <typename T> ref class A {};

int main()
{
	A<System::RuntimeArgumentHandle>^ b;
	A<System::Object^>^ b2;
}
