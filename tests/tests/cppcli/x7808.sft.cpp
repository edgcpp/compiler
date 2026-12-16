//type:fp
//options_all:--cppcli 
// VSWhidbey#366271
// t.cpp(9) : warning C4172: returning address of local variable or temporary

generic<class T>
ref struct R
{
	T% get()
	{
		return T();
	}
};
