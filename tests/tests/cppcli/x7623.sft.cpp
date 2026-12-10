//type:fp
//options_all:--cppcli
// EDGcpfe/12031
// From safecast_UDC_t02_001.C
value struct V{
int x;

V(int argx){x = argx;}
};
ref struct R{
int x;
static operator V(R^ r);
};
ref struct R2:public  R{};

R::operator V(R^ r)
{
  return V(r->x);
}

int main()
{
  R2^ r  =  gcnew R2();
  r->x   = 100;
  V udcv = safe_cast<V>(r);
  if(udcv.x ==r->x)return 0;
  else
  return 1;
}
