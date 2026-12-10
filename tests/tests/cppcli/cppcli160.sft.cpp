/* Created on 12/12/11. */
/* GNATS entry EDGcpfe/12509. */
//options_all:--cppcli
//type:fn
// This is accepted by VC10 in /clr mode
__interface A {
	generic <class T> ref class B {};
};
