#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TATE 5
#define N 100

int main()
{
  int i,len;
  char *arr[TATE],arr_input[TATE][N];

  for(i=1 ; i <= TATE; i++)
    {
      printf("input word #%d-> ",i);
      scanf("%s",arr_input[i-1]);
    }
  
  for(i = 0; i < TATE; i++)
    {
      len = strlen(arr_input[i]);
      arr[i] = malloc(sizeof(char) * len);
    }

  for(i = 0 ; i< TATE ; i++)
    {
      strcpy(arr[i],arr_input[i]);
    }
    
  for(i = 0; i < TATE; i++)
    {
      printf("Word #%d (Length: %d): %s\n", i+1, strlen(arr[i]), arr[i]);
      printf("\n");
    }
  
  for(i = 0; i < TATE; i++) free(arr[i]);

  return 0;
}
