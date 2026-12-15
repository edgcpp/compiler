//type:fp
//options_all:--c++20
//options:--g++ --gnu_version=130300:--strict
//remark:A pointer can be cast to an integer wide enough to hold it.
using size_type = decltype(sizeof(0));
static_assert(sizeof(size_type) >= sizeof(void*), "pointer width");
size_type wide(void *p) { return reinterpret_cast<size_type>(p); }
