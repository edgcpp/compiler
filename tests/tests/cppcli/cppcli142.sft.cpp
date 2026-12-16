/* Created on 10/18/11. */
/* GNATS entry EDGcpfe/12267. */
//options_all:--cppcli
//type:fp
template<typename From,typename To>
ref struct is_user_convertible_helper {
public:
    static const bool value = true;
};

template<typename From, typename To>
ref struct is_convertible {
  static const bool value = is_user_convertible_helper<From,To>::value;
};
