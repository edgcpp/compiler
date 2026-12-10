//type:fp
//options_all:--cppcli
// Default indexed properties
   public ref struct S {
     property int default[int,int] {
       int get(int, int) { return 0; }
       void set(int, int, int) { }
     }
   };

   int main() {
     S^ s = nullptr;
     s[1, 2] += 1;
     int i = s[1, 2];
   }
