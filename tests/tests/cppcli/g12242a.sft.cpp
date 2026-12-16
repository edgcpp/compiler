//remark:C++/CLI nontrivial property type constraints
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

struct N {};
ref struct R{
 N*  m_pn;
 property N prop {
   N get() {
     return *m_pn;
   }
   void set(N n) {
     m_pn = &n;
   }
 }
 R(){}
 R(N n) { }
};
int main() {
 R^ r = gcnew R();
}

