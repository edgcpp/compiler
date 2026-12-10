//remark:C++/CLI interfaces inherited "virtually"
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface class I1 {};
interface class I2 : I1 {};
ref class A : I1, I2 {};
int main() {
A ^h = gcnew A;
(I1 ^)h;
}
