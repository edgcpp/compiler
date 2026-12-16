//remark:C++/CLI events with template parameter types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be


using namespace System;
int fRes = 0;
enum struct temp {cold,windy,warm,hot};

public delegate int Del1( String^);



template<class T>
public value class ESource{
  T mdel1;
  public:
    event T MyEvent1 {
     void add(T e) {mdel1 +=e;  }
     void remove(T e){ mdel1 -= e; }
     int raise(String^ s) 
     {
       if(mdel1) 
         return mdel1->Invoke(s);
       return 0;
     }
}
  void work()
{
   switch(outside_temp )
  {
     case temp::cold:
        MyEvent1("stay warm inside");
        break;
     case temp::windy:
        MyEvent1("stay protected or fly kites");
        break;
     case temp::warm:
        MyEvent1("lets go hiking");
        break;
     case temp::hot:
        MyEvent1("Time for a swim");
        break;
  }
  }
     
  void Modify(temp t){outside_temp = t;}
  temp outside_temp;
};



ref struct ITWorker
{
  int Communicate(String^ s)
{
  Console::WriteLine(s);
  ++fRes;
  return 0;   
}
};

static void hook(ESource<Del1^>% es,ITWorker^ iw)
{
  es.MyEvent1::add(gcnew  Del1(iw,&ITWorker::Communicate)); 
}

static void unhook(ESource<Del1^>% es,ITWorker^ iw)
{
  es.MyEvent1::remove(gcnew  Del1(iw,&ITWorker::Communicate)); 
}

int main()
{
  ESource<Del1^> es;
  ITWorker iw;
hook(es,%iw);
es.Modify(temp::cold);
es.work();
es.Modify(temp::hot);
es.work();
es.Modify(temp::warm);
es.work();
unhook(es,%iw);
try {
es.work(); //no firing 
}
catch(System::NullReferenceException ^e)
{
}
return fRes - 3;
}

