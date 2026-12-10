//type:fp
//options_all:--cppcli
// Generic member selection
generic <class T>
where T: value class
void f(T t) {
 //t.ToString();
 t->ToString();
}
