/* Created on 07/15/11. */
/* GNATS entry EDGcpfe/11845. */
//options_all:--cppcli
//type:fp
interface class I {};
generic <typename T, typename U> where T : I, U ref class X {};
