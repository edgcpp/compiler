//remark:C++/CLI enum types
//options:--cppcli;fp:--cppcli -DNEG;fn

enum class E { e };
enum class E *p1;
enum struct E *p2;
#ifdef NEG
enum E *pn;
#endif

enum F { f };
enum F *q1;
#ifdef NEG
enum class F *qn;
enum struct F *qn2;
#endif
