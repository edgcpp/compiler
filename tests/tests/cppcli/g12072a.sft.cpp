//remark:C++/CLI overriding properties with named overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;


interface class I {
 property Object ^p {
   Object ^get();
 }
};

generic <typename T>
interface class G : I {
 property T p {
   T get();
 }
};

generic <typename T>
ref struct C : G<T> {

 // This shouldn't work as an implicit override (G<T>::p hides I::p)
 // virtual property Object ^p {
 //   Object ^get();
 // }
 virtual Object ^p1() = I::p::get;

 // This works as an implicit override for G<T>::p in lieu of p2 below
 // virtual property T p {
 //   T get();
 // }
 virtual T p2() = G<T>::p::get;
};

