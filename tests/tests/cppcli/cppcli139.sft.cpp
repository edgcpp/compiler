/* Created on 09/28/11. */
/* GNATS entry EDGcpfe/12289. */
//options_all:--cppcli
//type:fn
// force an typeref pointing to an error type
typedef asdfasdf Bar;
 
class Foo
{
  operator Bar()
  {}
};
