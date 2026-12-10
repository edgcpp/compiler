//remark:C++/CLI static constructors and generic classes
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

generic <class T>
public ref class GR {
 static GR();
};

generic <class T> static GR<T>::GR() {
}

