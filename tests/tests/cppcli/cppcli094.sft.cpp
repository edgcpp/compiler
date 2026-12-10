/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//options_all:--cppcli
//type:fn
//remark:should give error on void generic arg

generic <typename T> where T: value class ref class A {};

int main()
{
	A<void> ai;
}
