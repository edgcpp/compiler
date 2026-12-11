//type:cp
//options_all:--c++17 --g++ --gnu_version=150200
//remark:vector_size on a typedef of an intrinsic type member

// std::remove_cv<T>::type (and the other type-member intrinsics) is resolved
// without instantiating the class.  When T is a GNU vector type with no
// typedef name of its own -- as when it is deduced for a conversion function
// -- the generated C typedef must still carry vector_size.  Previously it was
// emitted as the element type and gcc rejected the generated C.

namespace std {
template <class T> struct remove_cv { using type = __remove_cv(T); };
template <class T> struct remove_const { using type = __remove_const(T); };
template <class T> struct remove_volatile {
  using type = __remove_volatile(T);
};
template <class T> struct remove_reference {
  using type = __remove_reference(T);
};
template <class T> struct remove_cvref { using type = __remove_cvref(T); };
template <bool, class T = void> struct enable_if {};
template <class T> struct enable_if<true, T> { using type = T; };
}

typedef long long m128 __attribute__((__vector_size__(16)));

struct RemoveCv {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::remove_cv<V>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

struct RemoveCvOfConst {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::remove_cv<const V>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

struct RemoveConst {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::remove_const<const V>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

struct RemoveVolatile {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::remove_volatile<volatile V>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

struct RemoveReference {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::remove_reference<V &>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

// libstdc++'s remove_cvref, and the Boost.UUID pattern, nest two intrinsics.
struct RemoveCvRef {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::remove_cv<
        typename std::remove_reference<V>::type>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

struct RemoveCvref {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::remove_cvref<V &>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

struct EnableIf {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using vector_type = typename std::enable_if<true, V>::type;
    return *reinterpret_cast<const vector_type *>(bytes);
  }
};

m128 f(const RemoveCv &s) { return s; }
m128 f_const(const RemoveCvOfConst &s) { return s; }
m128 f_c(const RemoveConst &s) { return s; }
m128 f_v(const RemoveVolatile &s) { return s; }
m128 f_r(const RemoveReference &s) { return s; }
m128 f_cr(const RemoveCvRef &s) { return s; }
m128 f_cvr(const RemoveCvref &s) { return s; }
m128 f_e(const EnableIf &s) { return s; }
