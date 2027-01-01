//options_all:-r -x -tused --disable-expensive-check=checking_pragmas
//options: --strict;cn

class Shape {
   int   filled;
   public:
      int   isfilled()  {return filled;}
      virtual void scale (float x,float y)=0;
};

void rotate_all(Shape shapes[])
{
 ;
}


