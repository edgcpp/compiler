//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class Point {
int Xor;
int Yor;
public:
property int X {
 int get()    { return Xor; }
 void set(int value) { Xor = value; }
}
property int Y {
 int get()    { return Yor; }
 void set(int value) { Yor = value; }
}
Point(int x, int y) {
 Move(x, y);
}
void Move(int x, int y) {   // absolute move
 X = x;
 Y = y;
}
void Translate(int x, int y) { // relative move
 X += x;
 Y += y;
}
};
extern "C" int printf(const char *, ...);
int main() {
 Point p(0, 0);
 p.Move(1, 2);
 printf("%d %d\n", p.X, p.Y);
}
