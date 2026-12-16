//remark:C++/CLI 
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template <class T>
auto f(array<T> ^p) -> decltype(p[1]);
int main() {
 array<int> ^h = nullptr;
 f(h);
}
