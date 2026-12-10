//remark:C++/CLI member operators
//options:--cppcli -r;fp
//eccp_command:eccp_cp_gen_be

ref class A {
public:
int operator *() { return 1; };
};
int main() {
A ^h = nullptr;
int i = *h;
}

