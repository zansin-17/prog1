#include <stdio.h>
#include "prog03.h"
#include <stdlib.h>

#ifdef TEST3
int main()
{
  Planet array[NPLANETS];
  printf("%d \n",input_planet(array));
  return 0;
}
#endif

int input_planet(Planet *p)
{
  FILE *fp;
  int i,error[4];
  
  if((fp = fopen("planet.txt","r")) == NULL)
    {
      printf("file not open\n");
      return -1;
    }
  for(i = 0 ; i < 4 ; i++)
    {
      error[i] = 0;
    }
  for(i = 0 ; i < NPLANETS ;i++)
    {
      error[0] = fscanf(fp,"%s",p[i].name);
      error[1] = fscanf(fp,"%lf",&p[i].radius);
      error[2] = fscanf(fp,"%lf",&p[i].density);
      error[3] = fscanf(fp,"%lf",&p[i].orbital_radius);
      if(error[0] == -1)
	{
	  return -1;
	}
      if(error[1] == -1)
	{
	  return -1;
	}
      if(error[2] == -1)
	{
	  return -1;
	}
      if(error[3] == -1)
	{
	  return -1;
	}
    }
  return 0;
}
