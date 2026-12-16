//remark:C++/CLI error recovery on context-sensitive keywords
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

  ref class S {
    property bad_id p1 {  // Undeclared "bad_id" previously resulted in a
      bad_id get();       // syntax error that caused the declaration of p2
    }                     // below to be skipped.  Now parsing proceeds with
                          // an ordinary error (no tokens are dropped).
    property int p2 {
      int get();
    }
  };

