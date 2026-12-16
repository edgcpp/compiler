/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//type:fn
//options_all:--cppcli 
public interface struct I { };

generic<class T> 
where T : I
public ref struct S
{
};

generic<class T2> 
where T2 : S<T2>
ref struct R
{
};

