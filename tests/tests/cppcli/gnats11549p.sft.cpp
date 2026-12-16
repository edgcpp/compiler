//type:fn
//options_all:--c++cli
class I {};
class E {
public:
  bool MoveNext();
  __declspec(property(get=GetCurrent)) I Current;
};
class C {
public:
  E GetEnumerator();
};
int main() { 
  C c;
  for each (I i in c);
}
