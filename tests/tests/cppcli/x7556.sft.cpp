//type:fp
//options_all:--cppcli
// interfaces are like virtual base classes
	interface struct I {};
	ref struct R: I {};
	
	void f(I ^hi) {
	  R ^hr = (R^)hi;
	}
