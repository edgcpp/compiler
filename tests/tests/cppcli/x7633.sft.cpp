//type:fp
//options_all:--cppcli
// EDGcpfe/12045
// From Microsoft test suite
public value struct V
{
        array<int>^ ar;
        static operator array<int>^%(V% v) { return v.ar; }
};

int main()
{
        V v;
        (array<int>^)v = gcnew array<int>(100);

        for(int i = 0; i < 100; ++i)
                v[i] = i * i;

        for(int i = 0; i < v[7]+v[6]+v[4]-1; ++i)
                if(v[i] != i * i)
                        return 1;

        return 0;
}
