#include <stdio.h>

#define TRUE 1
#define FALSE 0

int isAlpha(char);

int main()
{
  char c;
  
  printf("Input a character: ");
  while(1)
    {
      scanf("%c",&c);
      if(c == '\n') break;
      printf("ASCII code of '%c' is %d(0x%x).",c,c,c);
      if(isAlpha(c) == TRUE) printf("It's an alphabetic character.\n");
      else if(isAlpha(c) == FALSE) printf("It's a non-alphabetic character.\n");
    }
  return 0;
}

int isAlpha(char c)
{
  int x;
  if(c >= 'a' && c <='z' || c>='A' && c<= 'Z') x =TRUE;
  else x=FALSE;
  return x;
}
