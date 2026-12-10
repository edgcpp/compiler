//type:fp
//options_all:--cppcli
// Cast involving value types can require unboxing
interface class I {} ;
value struct V : public I {}; 
value struct V1: public I {}; 
int main() {    
  I^ i = nullptr;
  V1 v1  = (V1)(i);
}
