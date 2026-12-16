//type:fn
//options_all:--cppcli
// EDGcpfe/12230
// operator-> functions starting from a handle
ref struct R;
ref struct C {
        R^ operator ->();
};
ref struct R {
	void foo();
        C operator ->();
};

R ^f();
int main()
{
        int i = f()->foo();  // Error because R::foo is called,
                             // operator-> functions have a loop.
}
