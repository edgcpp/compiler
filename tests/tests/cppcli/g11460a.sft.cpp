//remark:C++/CLI named overriding type mismatch
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

/* This test exercises compiler behavior in the case of named overrides
   with covariant return types. */

struct a_point2d {
  int x;
  int y;
};  /* struct a_point2d */

struct a_point3d : public a_point2d {
  int z;
};  /* struct a_point3d */

ref class a_base_class {
public:
  virtual a_point2d* location() {
    return new a_point2d;
  }  /* a_base_class::location */
};  /* class a_base_class */

ref class a_derived_class : public a_base_class {
public:
  virtual a_point3d* location3d() = a_base_class::location {
    return new a_point3d;
  }  /* a_derived_class::location3d */
};  /* class a_derived_class */

