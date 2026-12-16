//type:fn
//options_all:--cppcli 
generic<class T>
ref struct R
{
	T% get()
	{
		return T(1, 2, 3);  // Error
	}
};
