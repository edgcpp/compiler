//type:fp
//options_all:--cppcli
// Operand of % can be an rvalue
// EDGcpfe/12231
private ref class R1 {
public:
  R1^ f(void){ return %R1(); }
};
