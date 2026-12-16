//type:fp
//options_all:--cppcli
// EDGcpfe/12372
enum class TestType
{
foo = 0,
bar = 1
};
int main()
{
TestType::foo.ToString();
}
