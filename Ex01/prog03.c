#include <stdio.h>

char scoreToGrade(int);
int gradeToPoint(char);

int main()
{
  char mark;
  int point,tanni,status,GPA,tannicount=0,GP;
  double GPcount=0;
  printf("評点と単位数を入力してください(Ctrl+Dで終了); ");
  char x;
  if(0 <= point && point < 35) x = 'F';
  else if(35 <= point && point < 50)x = 'D';
  else if(50 <= point && point < 65)x = 'C';
  else if(65 <= point && point < 80)x = 'B';
  else if(80 <= point && point <= 100)x = 'A';
  return x;
  while(1)
    {
     status = scanf("%d%d",&point,&tanni);
     if(status !=2)break;
     mark = scoreToGrade(point);
     tannicount += tanni;
     GP = gradeToPoint(mark);
     GPcount += GP*tanni;
     printf("%d点の評価は%cで,Grade Point (GP)は %dです.(%d  単位)\n",point,mark,GP,tanni);
    }
  GPA = (double)GPcount/tannicount;
  printf("GPA:%.3f,単位数:%d\n",GPA,tannicount);
  
  return 0;
}

char scoreToGrade(int point)
{
  char x;
  if(0 <= point && point < 35) x = 'F';
  else if(35 <= point && point < 50)x = 'D';
  else if(50 <= point && point < 65)x = 'C';
  else if(65 <= point && point < 80)x = 'B';
  else if(80 <= point && point <= 100)x = 'A';
  return x;
}

int gradeToPoint(char mark)
{
  int y;
  if(mark == 'F')y=0;
  else if(mark == 'D')y=0;
  else if(mark == 'C')y=2;
  else if(mark == 'B')y=3;
  else if(mark == 'A')y=4;
    
  return y;
}
