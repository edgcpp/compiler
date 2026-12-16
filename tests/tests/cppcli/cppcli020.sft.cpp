/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
generic <typename T> public ref class List : System::Collections::Generic::IList<T>, System::Collections::Generic::ICollection<T>, System::Collections::Generic::IEnumerable<T>, System::Collections::IList, System::Collections::ICollection, System::Collections::IEnumerable {
public: generic<typename T>
ref class __declspec(assembly_info(1, 0x0200033f)) SynchronizedList;
public: generic<typename T>
value class __declspec(assembly_info(1, 0x02000340)) Enumerator;
public: List();
public: List(int);
public: List(System::Collections::Generic::IEnumerable<T>^);
private: static bool IsCompatibleObject(System::Object^);
public: virtual void Add(T) sealed new;
private: virtual int __identifier("System.Collections.IList.Add")(System::Object^) sealed new = System::Collections::IList::Add;
public: void AddRange(System::Collections::Generic::IEnumerable<T>^);
public: System::Collections::ObjectModel::ReadOnlyCollection<T>^ AsReadOnly();
public: int BinarySearch(int, int, T, System::Collections::Generic::IComparer<T>^);
public: int BinarySearch(T);
public: int BinarySearch(T, System::Collections::Generic::IComparer<T>^);
public: virtual void Clear() sealed new;
public: virtual bool Contains(T) sealed new;
private: virtual bool __identifier("System.Collections.IList.Contains")(System::Object^) sealed new = System::Collections::IList::Contains;
public: generic<typename TOutput>
System::Collections::Generic::List<TOutput>^ ConvertAll(System::Converter<TOutput, TOutput>^);
public: void CopyTo(cli::array<T>^);
private: virtual void __identifier("System.Collections.ICollection.CopyTo")(System::Array^, int) sealed new = System::Collections::ICollection::CopyTo;
public: void CopyTo(int, cli::array<T>^, int, int);
public: virtual void CopyTo(cli::array<T>^, int) sealed new;
private: void EnsureCapacity(int);
public: bool Exists(System::Predicate<T>^);
public: T Find(System::Predicate<T>^);
public: System::Collections::Generic::List<T>^ FindAll(System::Predicate<T>^);
public: int FindIndex(System::Predicate<T>^);
public: int FindIndex(int, System::Predicate<T>^);
public: int FindIndex(int, int, System::Predicate<T>^);
public: T FindLast(System::Predicate<T>^);
public: int FindLastIndex(System::Predicate<T>^);
public: int FindLastIndex(int, System::Predicate<T>^);
public: int FindLastIndex(int, int, System::Predicate<T>^);
public: void ForEach(System::Action<T>^);
public: System::Collections::Generic::List::Enumerator<T> GetEnumerator();
private: virtual System::Collections::Generic::IEnumerator<T>^ __identifier("System.Collections.Generic.IEnumerable<T>.GetEnumerator")() sealed new = System::Collections::Generic::IEnumerable<T>::GetEnumerator;
private: virtual System::Collections::IEnumerator^ __identifier("System.Collections.IEnumerable.GetEnumerator")() sealed new = System::Collections::IEnumerable::GetEnumerator;
public: System::Collections::Generic::List<T>^ GetRange(int, int);
public: virtual int IndexOf(T) sealed new;
private: virtual int __identifier("System.Collections.IList.IndexOf")(System::Object^) sealed new = System::Collections::IList::IndexOf;
public: int IndexOf(T, int);
public: int IndexOf(T, int, int);
public: virtual void Insert(int, T) sealed new;
private: virtual void __identifier("System.Collections.IList.Insert")(int, System::Object^) sealed new = System::Collections::IList::Insert;
public: void InsertRange(int, System::Collections::Generic::IEnumerable<T>^);
public: int LastIndexOf(T);
public: int LastIndexOf(T, int);
public: int LastIndexOf(T, int, int);
public: virtual bool Remove(T) sealed new;
private: virtual void __identifier("System.Collections.IList.Remove")(System::Object^) sealed new = System::Collections::IList::Remove;
public: int RemoveAll(System::Predicate<T>^);
public: virtual void RemoveAt(int) sealed new;
public: void RemoveRange(int, int);
public: void Reverse();
public: void Reverse(int, int);
public: void Sort();
public: void Sort(System::Collections::Generic::IComparer<T>^);
public: void Sort(int, int, System::Collections::Generic::IComparer<T>^);
public: void Sort(System::Comparison<T>^);
public: cli::array<T>^ ToArray();
public: void TrimExcess();
public: bool TrueForAll(System::Predicate<T>^);
public: static System::Collections::Generic::IList<T>^ Synchronized(System::Collections::Generic::List<T>^);
private: static List();
private: cli::array<T>^ _items;
private: int _size;
private: int _version;
private: System::Object^ _syncRoot;
private: initonly static cli::array<T>^ _emptyArray;
private: literal int _defaultCapacity = static_cast<int>(0x4);
public: property int Capacity {
public: int get();
public: void set(int);
}
public: property int Count {
public: virtual int get() sealed new;
}
private: property bool __identifier("System.Collections.IList.IsFixedSize") {
private: virtual bool get() sealed new = System::Collections::IList::IsFixedSize::get;
}
private: property bool __identifier("System.Collections.Generic.ICollection<T>.IsReadOnly") {
private: virtual bool get() sealed new = System::Collections::Generic::ICollection<T>::get_IsReadOnly;
}
private: property bool __identifier("System.Collections.IList.IsReadOnly") {
private: virtual bool get() sealed new = System::Collections::IList::IsReadOnly::get;
}
private: property bool __identifier("System.Collections.ICollection.IsSynchronized") {
private: virtual bool get() sealed new = System::Collections::ICollection::IsSynchronized::get;
}
private: property System::Object^ __identifier("System.Collections.ICollection.SyncRoot") {
private: virtual System::Object^ get() sealed new = System::Collections::ICollection::SyncRoot::get;
}
public: property T Item[int] {
public: virtual T get(int) sealed new;
public: virtual void set(int, T) sealed new;
}
private: property System::Object^ __identifier("System.Collections.IList.Item")[int] {
private: virtual System::Object^ get(int) sealed new = System::Collections::IList::Item::get;
private: virtual void set(int, System::Object^) sealed new = System::Collections::IList::Item::set;
}
};   /* List */
