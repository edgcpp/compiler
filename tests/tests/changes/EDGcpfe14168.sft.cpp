//type:fn
//options_all:--c++11
//remark:[4.8] C++11: User-defined conversions to std::nullptr_t in comparisons
// 6/20/13  [EDGcpfe/14168]
//
// C++11: User-defined conversions to std::nullptr_t and comparison operators
//
// The original change allowed user-defined conversions to std::nullptr_t
// when resolving relational and equality operators.
//
// Core issue 1512 subsequently disallowed relational comparisons of two
// std::nullptr_t operands.
namespace std { using nullptr_t = decltype(nullptr); }
struct X { operator std::nullptr_t() { return nullptr; } } x;
bool b = x < x;  // Error.
