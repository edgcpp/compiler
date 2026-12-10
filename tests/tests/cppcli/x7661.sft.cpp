//type:fp
//options_all:--cppcli
// Increment of property
public value struct V2_and
{
        property int m;
        V2_and(int i) { m = i; }

        V2_and operator &&(V2_and% rhs)
        {
                return V2_and(rhs.m++ + m);
        }
};
