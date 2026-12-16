//remark:C++/CLI extended access specifiers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public ref class B {
internal:
  void f();
protected public:
  virtual void f(int);
private protected:
  virtual void g();
};

ref struct D: B {
  virtual void g() override;
};

int main() {
  B ^h = gcnew B;
  h->f(1);
}

