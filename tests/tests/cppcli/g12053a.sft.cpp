//remark:C++/CLI interfaces derive from System::Object
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct I {
};

void g(I ^h) {
  System::String ^s = h->ToString();
}

