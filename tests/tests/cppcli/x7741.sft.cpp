//type:fp
//options_all:--cppcli 
interface struct I
{
	int foo();
};

ref struct S : public I
{
	generic<class T> 
	where T : I 
	int q(T t) 
	{
		return t->foo() + t->GetHashCode();
	}

	virtual int foo()
	{
		return 123;
	}
};

int main()
{
	S^ s = gcnew S;
	return !(s->q(s) == 123+s->GetHashCode());
	
}
