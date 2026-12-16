/* Created on 02/22/12. */
/* GNATS entry EDGcpfe/12292. */
//options_all:--cppcli
//type:fn
public interface struct I {
  interface struct IN {
//      void f();
  };
};

ref class X {
	ref class IN {
		void f();
	};
};

ref struct R: I::IN, X {
  virtual void g() = IN::f;
};
