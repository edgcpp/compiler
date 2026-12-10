/* Created on 01/24/11. */
//options_all:--cppcli
//type:fp
	ref class Object {};
	ref struct S {
	  S(const S^){}
	  S(){}
	  ref class EventArgs {};
	 public: delegate void EH(Object^, EventArgs^ e);
	  static event EH^ E {
	    static void add(EH^ e);
	    void remove(EH^ e);
	    void raise(Object^ o, EventArgs^ e);
	  }
	};

	void S::E::add(EH^){}
	void S::E::remove(EH^){}
	void S::E::raise(Object^, EventArgs^){}
