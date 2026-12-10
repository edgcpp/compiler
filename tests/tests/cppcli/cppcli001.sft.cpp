/* Created on 01/24/11. */
//options_all:--cppcli
//type:fp
	ref struct S {
	  S(const S^){}
	  S(){}
	  static property int P {
	    int get();
	    void set(int);
	  }
	  void g() {
             P::set(1);
	  }
	  ref struct X {
            void f() {
              S s;
              s.P::set(1);
            }
          };
	};
