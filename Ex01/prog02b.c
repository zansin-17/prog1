#include <stdio.h>

#define TRUE 1
#define FALSE 0

int isAlpha(char);
int isUpper(char);

int main()
{
  char c;
  
  printf("Input a character: ");
  while(1)
    {
      scanf("%c",&c);
      if(c == '\n') break;
      printf("ASCII code of '%c' is %d(0x%x).",c,c,c);
      if(isAlpha(c) == TRUE)
	{
	  if(isUpper(c)== TRUE)printf("It's an upper-case character.\n");
	  else if (isUpper(c)== FALSE) printf("It's an lower-case character.\n");
	}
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

int isUpper(char c)
{
  int y;
  if(c >= 'a' && c <='z')y=FALSE;
  else if(c>='A' && c<= 'Z')y=TRUE;
  return y;
}
