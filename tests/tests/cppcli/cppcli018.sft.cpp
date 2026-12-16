/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
value class IntPtr  //: System::Runtime::Serialization::ISerializable
{
public: bool IsNull();
public: IntPtr(int);
public: IntPtr(long long);
public: IntPtr(void*);
//private: virtual void __identifier("System.Runtime.Serialization.ISerializable.GetObjectData")(System::Runtime::Serialization::SerializationInfo^, System::Runtime::Serialization::StreamingContext) sealed new = System::Runtime::Serialization::ISerializable::GetObjectData;
public: virtual bool Equals(System::Object^) override;
public: virtual int GetHashCode() override;
public: int ToInt32();
public: long long ToInt64();
public: virtual System::String^ ToString() override;
public: System::String^ ToString(System::String^);
public: static System::IntPtr Add(System::IntPtr, int);
public: static System::IntPtr Subtract(System::IntPtr, int);
public: void* ToPointer();
private: IntPtr(System::Runtime::Serialization::SerializationInfo^, System::Runtime::Serialization::StreamingContext);
private: void* m_value;
public: initonly static System::IntPtr Zero;
public: static property int Size {
public: static int get();
}
};   /* IntPtr */
