//type:fp
//options_all:--cppcli
// EDGcpfe/11853
//  integral/floating promotion or integral/floating conversion chosen over boxing
#define ASSERT(x) x
int g(char^ c) { return 0; }
int g(int i) { return 1; }
int i(float^ f) { return 0; }
int i(double d)  { return 1; }

int main()
{
	char c = 'c';
	float l = 2.0f;

	ASSERT(g(c) == 1);
	ASSERT(i(l) == 1);

}
