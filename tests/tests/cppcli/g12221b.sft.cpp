//remark:C++/CLI overriding and inherited constraints
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public interface struct P
{
        int f();
};

public interface struct Q
{
        int g();
};

public ref struct W : P,Q
{
        virtual int f()
        {
                return 123;
        }
        virtual int g()
        {
                return 456;
        }
};

generic<class M> public interface struct I
{
        generic<class T>
        where T : P
        virtual int f(T t);

        generic<class T, class U>
        where T : P
        where U : Q
        virtual int f(T t, U u);
};

generic<class M> public ref struct R : I<M>
{
        generic<class T>
        where T : P
        virtual int f( T t )
        {
                return -1;
        }

        generic<class T, class U>
        where T : P
        where U : Q
        virtual int f(T t, U u)
        {
                return t->f() + u->g();
        }
};
public ref struct R2 : R<R2^>
{
        generic<class T1>
        virtual int f(T1 t) override
        {
                return t->f();
        }

};

