//remark:__underlying_type substitution
//options:--c++11 --parse --type_trait;fp:--cppcli --parse;fp

template <typename T>
struct underlying_type
{
    typedef __underlying_type(T)  type;
};

template <typename T>
typename underlying_type<T>::type f(T) { return 0; }

enum E { E0, E1, E2 };

int main()
{               
    f(E0);
}
