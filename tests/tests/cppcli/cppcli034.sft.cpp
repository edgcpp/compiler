/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
namespace System {
namespace Collections {
namespace Generic {
generic<typename T> public ref class List2 : System::Collections::Generic::IList<T>, System::Collections::Generic::ICollection<T>, System::Collections::Generic::IEnumerable<T>, System::Collections::IList, System::Collections::ICollection, System::Collections::IEnumerable {  public: List2();
  public: List2(int);
  public: List2(System::Collections::Generic::IEnumerable<T>^);
  public: virtual void Add(T) sealed new;
  public: void AddRange(System::Collections::Generic::IEnumerable<T>^);
  public: System::Collections::ObjectModel::ReadOnlyCollection<T>^ AsReadOnly();
  public: int BinarySearch(int, int, T, System::Collections::Generic::IComparer<T>^);
  public: int BinarySearch(T);
  public: int BinarySearch(T, System::Collections::Generic::IComparer<T>^);
  public: virtual void Clear() sealed new;
  public: virtual bool Contains(T) sealed new;
  public: void CopyTo(cli::array<T>^);
  public: void CopyTo(int, cli::array<T>^, int, int);
  public: virtual void CopyTo(cli::array<T>^, int) sealed new;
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
  public: Enumerator<T> GetEnumerator();
  public: System::Collections::Generic::List<T>^ GetRange(int, int);
  public: virtual int IndexOf(T) sealed new;
  public: int IndexOf(T, int);
  public: int IndexOf(T, int, int);
  public: virtual void Insert(int, T) sealed new;
  public: void InsertRange(int, System::Collections::Generic::IEnumerable<T>^);
  public: int LastIndexOf(T);
  public: int LastIndexOf(T, int);
  public: int LastIndexOf(T, int, int);
  public: virtual bool Remove(T) sealed new;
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
  public: property int Capacity {  public: void set(int);
  public: int get();
  }  public: property int Count {  public: virtual int get() sealed new;
  }  public: property T Item[int] {  public: virtual void set(int, T) sealed new;
  public: virtual T get(int) sealed new;
  }  };
  
} /* Generic */
} /* Collections */
} /* System */
