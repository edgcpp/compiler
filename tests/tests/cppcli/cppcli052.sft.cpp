/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
//remark:override checking of properties
generic<typename T>
public interface class ICollection {
	public: property int Count {
		public: virtual int get();
	}
	public: property bool IsReadOnly {
		public: virtual bool get();
	}
};  /* ICollection */

ref class X : ICollection<int> {};

int main()
{
}
