//remark:C++/CLI value class constructors
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public value struct V
{
                int m;
                V(int i) : m(i) { }

                static operator V(char c) { V v; v.m = c + 'a'; return v; }
                static operator V(bool b) { V v; v.m = b ? 10 : 15; return v; }
                static operator V(int i) { V v; v.m = i; return v; }
};


int f() { return 5; }
char g() { return 2; }
bool h() { return true; }

int main()
{
                V v;

                v = f();
                v = g();
                v = h();
}

