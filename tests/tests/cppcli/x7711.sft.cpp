//type:fp
//options_all:--cppcli
// Operand of % can be an rvalue
// EDGcpfe/12231
private ref class R1 {
R1 ff();
public:
  R1^ f(void){ return %ff(); }
};
