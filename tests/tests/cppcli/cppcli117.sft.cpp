/* Created on 08/23/11. */
/* GNATS entry EDGcpfe/11986. */
//type:fn
//options_all:--cppcli 
//test explicit constraint for generic function in non-generic class
//implenet the virtual generic function in non-generic class
using namespace System;

generic<class T> ref class A {
public:
	virtual int foo(T t) { return 99;}

};

interface struct I {
	generic <class T> 
	where T: A<int>
	int foo(T t);
};


interface struct I2 {
	generic <class T> 
	where T: A<A<int>^>
	int foo(T t);
};

ref class B: public A<int> {
public:
	int foo(int i){
			return i;
	}
};

ref class C : public I {
public:
	
		generic <class T> 
		where T: A<int>

		virtual int foo(T t) {
			return 	t->foo(10);
		}
};

generic <class T> ref class Con: public A<T> {};


int main() {
		int err = 0;
		I^ i = gcnew C;
		C^ c = gcnew C;		
		
		i->foo(10);
		c->foo(10);
		i->foo(gcnew Con<double>());
		c->foo(gcnew Con<double>());

		if (err == 0)
		{
			Console::WriteLine("Passed");
		}
}


