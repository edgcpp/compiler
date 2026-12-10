//remark:Using-declarations for constructors and destructors
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

/* This is a negative test.  It attempts a member using declaration of a static
   constructor.  This test was primarily to ensure code coverage of some edits
   to the EDG codebase. */
ref class an_object {
public:
  /* Declare a static constructor. */
  static an_object();
};

ref class another_object {
public:
  /* This attempt to bring the constructor symbol into scope will trigger
     a diagnostic. */
  using an_object::an_object;
  int foo();
};
