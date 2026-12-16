//remark:Out-of-class enumerator constant scope
//options:--cppcli;fp

namespace N {

    public  ref class Outer {
      public:
        /*orig. managed*/ enum E;
    };
    /*orig. managed*/ enum Outer::E {a,b};

    int foo(Outer::E a)
    {
        return a;
    }
}

int main() {
     return N::foo(N::Outer::b)-1;
}
