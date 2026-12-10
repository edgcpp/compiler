/* Created on 08/30/11. */
/* GNATS entry EDGcpfe/11840. */
//options_all:--cppcli
//type:fp
extern "C" int printf(const char *, ...);

generic <typename T> [xxx] delegate void X(T);

generic <typename T> void g(T) {
	printf("In g(T)\n");
}

int main()
{
	X<int>^ x;
	x += gcnew X<int>(&g);
	x(1);
}
