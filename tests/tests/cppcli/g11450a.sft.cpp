//remark:C++/CLI BeginInvoke and EndInvoke delegate members
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

ref struct S {
  S() {}
  S(S%) {}
};

// Forward references
void work(S) {}

delegate void D(S);

void when_done(IAsyncResult ^ar) {
    D^ d = static_cast<D^>(ar->AsyncState);
    d->EndInvoke(ar);
}

int main() {
    S s;
    D^ d = gcnew D(work);
    AsyncCallback^ cb = gcnew AsyncCallback(when_done);
    d->BeginInvoke(s, cb, d);
}


