//options_all:--cppcli
//type:fn
public interface class ICollection {
        public: property int Count {
                public: virtual int get();
        }
        public: property bool IsReadOnly {
                public: virtual bool get();
        }
};  /* ICollection */

ref class X : ICollection {};

int main()
{
}
