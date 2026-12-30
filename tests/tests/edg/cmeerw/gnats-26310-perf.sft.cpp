//type:fp
//options:--c++11 --disable-expensive-check=all --pending_instantiations 1000

template<int N> struct C : C<N-1>
{ };

template<>
struct C<0>
{
  int i;
};

C<500> c500;
