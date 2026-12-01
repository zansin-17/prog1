#include<stdio.h>

#define func1(x,y) x * x + y * y
#define func2(x,y) (x) * (x) + (y) * (y)
#define func3(x,y) ((x) * (x) + (y) * (y))

int funcf(int,int);

int main()
{
  char *rgt = "Right!", *wng = "Wrong!", *judge;
  int a = 2, b = 3, c = 4, result;

  result = func1(a+1,b);
  judge = result == funcf(a+1,b) ? rgt: wng;
  printf("%d + 1 * %d + 1 + %d * %d : %d : %s\n",a,a,b,b,result,judge);

  result = func2(a+1,b);
  judge = result == funcf(a+1,b) ? rgt: wng;
  printf("(%d+1) * (%d+1) + (%d) * (%d) : %d : %s\n",a,a,b,b,result,judge);

  result = func2(a,b)*c;
  judge = result == funcf(a,b)*c ? rgt: wng;
  printf("(%d) * (%d) + (%d) * (%d) * %d : %d : %s\n",a,a,b,b,c,result,judge);

  result = func3(a,b)*c;
  judge = result == funcf(a,b)*c ? rgt: wng;
  printf("((%d) * (%d) + (%d) * (%d)) * %d : %d : %s\n",a,a,b,b,c,result,judge);

  return 0;
}

int funcf(int x, int y)
{
  return x * x + y * y;
}
