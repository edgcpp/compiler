//type:fp
//options:--cppcli
// Rescan of CLI subscript
template <class T>
auto f(array<T> ^p) -> decltype(p[1]);
int main() {
array<int> ^h = nullptr;
f(h);
}
