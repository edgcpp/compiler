//type:fp
//options_all:--cppcli
// safe_cast allows handle-to-interface to handle-to-interface even
// if the interfaces are not base/derived.
// EDGcpfe/12139
interface class I {};
interface class IL : public I {};
interface class IR : public I {};
interface class IF{};
ref class C : public IL, public IR {};
ref class F:  public C, public IF{};

int main()
{
       {
         IL ^il = gcnew C;
         IR^ ir = safe_cast<IR^>(il);
       }
       {
         IR^ir = gcnew F;
         IF^ ifr = safe_cast<IF^>(ir);
       }
}
