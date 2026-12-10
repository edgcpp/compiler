//remark:C++/CLI error recovery with cv-qualifiers on managed class methods
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


using namespace System;
public delegate void Del(int);

[event_source(managed)]
ref class A {
public: 
        event Del^ MyEvent {
public:
                void add (Del^ d) const{}
         
                void remove (Del^ d) volatile {
                }
                void raise (int) const{
                }
                
        }

};

int main() { 
        A^ a = new A;
        a->MyEvent(10);
        return 0;
}
