/* Created on 01/24/11. */
//options_all:--cppcli
//type:fp
	ref struct S {
	  property int PPP {
	    int get();
	    void set(int);
	  }
	};
	void S::PPP::set(int x) {}
	int S::PPP::get() { return 1; }
