//type:fp
//options_all:--cppcli
// Static conversion functions
ref class ConvertMe
{
public:
                ConvertMe() {}
                ConvertMe(const ConvertMe%) {}
                static operator ConvertMe(double x) { return ConvertMe();}
               
};
