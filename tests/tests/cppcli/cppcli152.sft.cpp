/* Created on 11/18/11. */
/* GNATS entry EDGcpfe/12452. */
//options_all:--cppcli
//type:fn
class NativeClass
{
public:
static int StaticData;
static void Howdy() {}
};

void Test()
{
NativeClass.StaticData = 4; //<- Should error
NativeClass.Howdy(); //<- Should error
}
