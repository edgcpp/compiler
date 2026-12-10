/* Created on 08/23/11. */
/* GNATS entry EDGcpfe/11986. */
//type:fn
//options_all:--cppcli 
//int doesn't match the constraint 'P'

//#Expects: Error:(19).*C3214.*


generic<class T> public ref struct R
{
	ref struct P { };
	ref struct Q : P { };
	
	generic<class U>
	where U : P
	void f(U) { }
};

int main()
{
	R<int>^ r = gcnew R<int>;
	r->f(5);
}

