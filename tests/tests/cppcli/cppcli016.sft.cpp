/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
ref class Y {
	Y(){}
};
ref class X {
	X(){}
	initonly static Y y;
};
