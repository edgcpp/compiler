//type:fn
//remark:Qualified declarator naming a type declared in an inline namespace
//options:--c++11:--c++17
// A qualified declarator that names a class, enum, or typedef found through
// an inline namespace made the front end fail an internal assertion instead
// of reporting that the declaration is incompatible with the type.
namespace foo {
  inline namespace v1 {
    class bar {};
    enum en {};
    typedef int td;
    extern int var;
    void fn(int);
  }
}

// Members of the inline namespace can still be defined this way.
int foo::var = 1;
void foo::fn(int) {}

blah foo::bar;                  // Error: blah undefined; incompatible.
int foo::bar;                   // Error: incompatible with class.
int foo::en;                    // Error: incompatible with enum.
int foo::td;                    // Error: incompatible with typedef.
void foo::bar() {}              // Error: incompatible with class.
void foo::en() {}               // Error: incompatible with enum.

// "consteval" is not a keyword before C++20.
consteval foo::bar func() { return {}; }
