//type:fp
//options_all:--cppcli --parse_templates
// EDGcpfe/12661
template <typename T>
ref class Foo
{
  typedef T PropertyType;

  property PropertyType m_prop;

  Foo(PropertyType^ p)
  {
    m_prop = p;
  }
};
