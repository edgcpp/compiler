/* Created on 08/30/11. */
/* GNATS entry EDGcpfe/11840. */
//options_all:--cppcli
//type:fn
extern "C" int printf(const char *, ...);

generic <typename T> delegate void X(T);

void g(char) {
	printf("In g(char)\n");
}

int main()
{
	X<int>^ x;
	x += gcnew X<int>(&g);
	x(1);
}
