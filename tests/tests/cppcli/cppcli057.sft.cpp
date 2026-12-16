/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
// Status of this is unclear -- VC++ aborts
generic <typename T> void f(T) {
	[](){
		T t;
	}();
}
