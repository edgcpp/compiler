//type:fp
//options_all: --c++23 --type_traits_helpers

template<class T> union U { T member; };

struct CopyFirst {
  CopyFirst& operator=(CopyFirst const&);
  template<class T> CopyFirst& operator=(T&&);
};

struct TemplateFirst {
  template<class T> TemplateFirst& operator=(T&&);
  TemplateFirst& operator=(TemplateFirst const&);
};

struct Move {
  Move& operator=(Move&&);
  template<class T> Move& operator=(T&&);
};

struct TemplateOnly {
  template<class T> TemplateOnly& operator=(T&&);
};

static_assert(sizeof(U<CopyFirst>) > 0);
static_assert(sizeof(U<TemplateFirst>) > 0);
static_assert(sizeof(U<Move>) > 0);
static_assert(sizeof(U<TemplateOnly>) > 0);

static_assert(!__is_assignable(U<CopyFirst>&, U<CopyFirst> const&));
static_assert(!__is_assignable(U<TemplateFirst>&, U<TemplateFirst> const&));
static_assert(!__is_assignable(U<Move>&, U<Move>&&));
static_assert(__is_trivially_assignable(U<TemplateOnly>&,
                                        U<TemplateOnly> const&));
