/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
template <class T> void f(T) {}
ref class X { private: X(){} };
generic <typename T> where T : X void g(T) {
	T t;
	struct X {
		void h() {
			T t;
			f(t);
		}
	};
	X x;
	x.h();
}


