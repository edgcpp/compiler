/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//type:fp
//options_all:--cppcli 

public ref class Q {};

generic <class T>
where T : Q
public interface class I { };
	
ref class R;

public ref class R : public I<R^>, Q { };

void f(I<R^>^ i) { }
