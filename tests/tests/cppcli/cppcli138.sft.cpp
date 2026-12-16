/* Created on 09/26/11. */
/* GNATS entry EDGcpfe/12286. */
//options_all:--cppcli
//type:fn
using namespace System;

template <class T> ref class R {
};

template <class T> value class R<T%> {
};

template <class T> interface class R<T^>;

template <class T> class R<T*>;



template <class T> value class V {
};

template <class T> ref class V<T^> ;

template <class T> interface class V<T%>{
};

template <class T> class V<T*>{
};




template <class T> interface class I {
};

template <class T> ref class I<T%> {
};

template <class T> value class I<T*>;

template <class T> class I<T^>{
};



template <class T> class N {
};

template <class T> ref class N<T*> {
};

template <class T> value class N<T%> {};

template <class T>interface class N<T^>{
};


