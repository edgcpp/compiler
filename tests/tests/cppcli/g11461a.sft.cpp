//remark:C++/CLI named overriding
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class an_unrelated_object {
public:
  virtual void unrelated_method() {
  }  /* an_unrelated_object::an_unrelated_object */
};  /* class an_unrelated_object */

ref class an_object {
public:
  virtual void method() = an_unrelated_object::unrelated_method {
  }  /* an_object::method */
};  /* class an_object */
