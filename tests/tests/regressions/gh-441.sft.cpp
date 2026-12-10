//type:cp
//options_all:--c++17 --g++ --gnu_version=150200
//remark:vector_size on a typedef of an unnamed vector type

// When a GNU vector type has no typedef name of its own -- as when it is
// deduced for a conversion function -- a generated C typedef must still carry
// vector_size.  That includes an intrinsically-resolved member such as
// std::remove_cv<T>::type, and a pointer to or an array of the vector.
// Previously the vector was emitted as its element type and gcc rejected the
// generated C.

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

// A pointer to, or an array of, the unnamed vector.  The attribute belongs on
// the nested type; emitting it only when the typedef itself is the vector
// dropped it (generated as "typedef long long *P" / "typedef long long A[2]").
struct PointerToVector {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using P = V *;
    return *(P)bytes;
  }
};

struct ArrayOfVector {
  alignas(16) unsigned char bytes[32];
  template <typename V> operator V() const {
    using A = V[2];
    return (*(A *)bytes)[0];
  }
};

// The same, through an intrinsically-resolved member.
struct PointerToRemoveCv {
  alignas(16) unsigned char bytes[16];
  template <typename V> operator V() const {
    using P = const typename std::remove_cv<V>::type *;
    return *(P)bytes;
  }
};

struct ArrayOfRemoveCv {
  alignas(16) unsigned char bytes[32];
  template <typename V> operator V() const {
    using A = typename std::remove_cv<V>::type[2];
    return (*(const A *)bytes)[0];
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
m128 f_ptr(const PointerToVector &s) { return s; }
m128 f_arr(const ArrayOfVector &s) { return s; }
m128 f_ptr_cv(const PointerToRemoveCv &s) { return s; }
m128 f_arr_cv(const ArrayOfRemoveCv &s) { return s; }
