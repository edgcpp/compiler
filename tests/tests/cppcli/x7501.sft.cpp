//type:fp
//options_all:--cppcli
// Static conversion functions
extern "C" int printf(char const*, ...);
ref struct D;
ref struct B {
static operator D^(B^) { printf("B^->D^\n"); return nullptr; }
};
ref struct D: B {
static operator B^(D^) { printf("D^->B^\n"); return nullptr; }
};

void f(B ^hb) {
D ^hd = (D^)hb;
hb = hd;
}

int main() {
B ^hb = nullptr;
f(hb);
}
