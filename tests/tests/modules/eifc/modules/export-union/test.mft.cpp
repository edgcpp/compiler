//type:rp
//module_files:u.ixx
//options_all:--c++20
//remark:A module interface that uses a union type can be written

import u;

int main() {
  U u;
  u.i = 3;
  return get(u) == 3 ? 0 : 1;
}
