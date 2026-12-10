/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
int f(){return 0;}
class X {
	friend int ::f();
};

int main() {
int::Parse p;
}
