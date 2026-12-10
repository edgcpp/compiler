/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
generic<typename T>
public interface class ICollection {
	public: virtual void Add(T);
	public: virtual void Clear();
	public: virtual bool Contains(T);
	public: virtual void CopyTo(cli::array<T>^, int);
	public: virtual bool Remove(T);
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
