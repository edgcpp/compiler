//type:fn
//options_all:--cppcli
/*
  Unboxing with Valuetypes- 
  Compile fine,cast exception at runtime
  
*/


interface struct I1{};
interface struct I2{};
value struct VI:public I2{
      
};
value struct errVI:public I1{
       
};


int main()
{
  I2^ refi = VI();

  errVI vi   = safe_cast<errVI>(refi); //should err
  return 1; 
}

//#Expects: Error: (22).*C2682
