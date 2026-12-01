#include <stdio.h>
#include <stdlib.h>

#define BLACK '1'
#define WHITE '0'


char **pbm_alloc(int, int);
void   pbm_free(char **, int, int);
char **pbm_read(int *x, int *y);
void   pbm_write(char **, int, int);
char **pbm_erode(char **pbm, int x, int y);  /* エロージョンを行う関数 */
char **pbm_dilate(char **pbm, int x, int y); /* ダイレーションを行う関数 */

int main(int argc, char *argv[]) {
  
  char **pbm1, **pbm2;
  int ix,iy;
  
  pbm1 = pbm_read(&ix,&iy);
  if(pbm1==NULL){
    fprintf(stderr,"Invalid image format.");
    exit(1);
  }
  
#ifdef ERODE
  pbm2=pbm_erode(pbm1,ix,iy);
  pbm_free(pbm1,ix,iy);
#elif DILATE
  pbm2=pbm_dilate(pbm1,ix,iy);
  pbm_free(pbm1,ix,iy);
#else
  pbm2=pbm1;
#endif
  
  /* 画像を書きだす */
  pbm_write(pbm2,ix,iy);
  /* 画像領域の解放 */
  pbm_free(pbm2,ix,iy);
  return 0;
}

/********************************************/
/* 画像データ用の2次元配列確保              */
/* x, y: 確保する2次元配列の大きさ          */
/********************************************/
char **pbm_alloc(int x, int y)
{
  char **data;
  int i,j;
  
  if((data = (char **)malloc( y * sizeof(char *))) == NULL)
  {
    free(data);
    return NULL;
  }
  for(i = 0 ; i < y ; i++)
    {
      if((data[i] = (char *)malloc( x * sizeof(char))) == NULL)
	{
	  for(j = 0 ; j < y ; j++)
	    {
	      free(data[j]);
	      free(data);
	      return NULL;
	    }
	}
    }
  
return data;
}

void  pbm_free(char **pbm, int x, int y) {
  /* この関数は完成している */
  int i;
  for (i = 0; i<y; i++)
    free(pbm[i]);
  free(pbm);
}

void   pbm_write(char **pbm, int x, int y) {
  /* この関数は完成している */
  int i, j;
  /* 最初にP1とx,yの画素数を出力 */
  printf("P1\n");
  printf("%d %d\n", x, y);
  /* 実際のデータ出力 */
  for (i = 0; i < y; i++) {
    for (j = 0; j < x; j++) {
      printf("%c ", pbm[i][j]);
    }
    printf("\n");
  }
}

/********************************************/
/* 画像データの読み込み                     */
/* x, y: 画像データの大きさ                 */
/********************************************/
char **pbm_read(int *x, int *y) {
  /* この関数は未完成であり、問題2の完成対象である */
  char **data;
  int i,j,x_size,y_size,a,b;
  
  if (getchar() != 'P' || getchar() != '1'){
    return NULL;
  }
  
  scanf("%d", &x_size);
  scanf("%d", &y_size);

  data = pbm_alloc(x_size, y_size);
  
  for (i = 0; i < y_size; i++){
    for (j = 0; j < x_size; j++){
      /* scanf入力データがおかしいかＥＯＦになった場合             */
      /* この際、" %c"とすることで空白、改行、タブなどは読み飛ばす */
      if(scanf(" %c",&data[i][j]) != 1){
	for(a = 0 ; a < y_size ; a++) free(data[a]);
	free(data);
	return NULL;
      }
      
      if(data[i][j] != WHITE && data[i][j] != BLACK){
	for(b = 0 ; b < y_size ; b++) free(data[b]);
	free(data);
	return NULL;
      }
    }
  }
  
  /* サイズの設定 */
  *x = x_size;
  *y = y_size;
  return data;
}


char **pbm_erode(char **pbm, int x, int y)
{
  int i,j;
  char **data;
  data = pbm_alloc(x,y);
  
  for(i = 1 ; i < y-1 ; i++)
    {
      for(j = 1 ; j < x-1 ; j++)
	{
	  if(pbm[i-1][j] == BLACK && pbm[i+1][j] == BLACK  && pbm[i][j+1] == BLACK  && pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
	  else data[i][j] = WHITE;
	}
    }

  i = 0;/*上辺*/
  for(j = 1 ; j < x-1 ; j++)
    {
      if(pbm[i][j] == BLACK && pbm[i+1][j] == BLACK  && pbm[i][j+1] == BLACK  && pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }
  
  i = y-1;/*under*/
  for(j = 1 ; j < x-1 ; j++)
    {
      if(pbm[i][j] == BLACK && pbm[i-1][j] == BLACK  && pbm[i][j+1] == BLACK  && pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }
  
  j = x - 1;/*right*/
  for(i = 1 ; i < y-1 ; i++)
    {
      if(pbm[i-1][j] == BLACK && pbm[i][j] == BLACK  && pbm[i][j-1] ==  BLACK && pbm[i+1][j] == BLACK)data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }
  
  j = 0;/*left */
  for(i = 1 ; i < y-1 ; i++)
    {
      if(pbm[i-1][j] == BLACK && pbm[i][j] == BLACK  && pbm[i][j+1] && pbm[i+1][j] == BLACK)data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }
  
  /*courner*/
  i = 0;
  j = 0;
  if(pbm[i+1][j] == BLACK && pbm[i][j] == BLACK  && pbm[i][j+1] == BLACK) data[i][j] = BLACK;
  else data[i][j] = WHITE;
  
  i = 0;
  j = x - 1;
  if(pbm[i][j-1] == BLACK && pbm[i][j] == BLACK  && pbm[i+1][j] == BLACK) data[i][j] = BLACK;
  else data[i][j] = WHITE;
  
  i = y -1;
  j = 0;
  if(pbm[i-1][j] == BLACK && pbm[i][j] == BLACK  && pbm[i][j+1] == BLACK) data[i][j] = BLACK;
  else data[i][j] = WHITE;
  
  i = y - 1;
  j = x - 1;
  if(pbm[i-1][j] == BLACK && pbm[i][j] == BLACK  && pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
  else data[i][j] = WHITE;
  
  
  return data;
}

char **pbm_dilate(char **pbm, int x, int y)
{
  int i,j;
  char **data;
  data = pbm_alloc(x,y);
  
  for(i = 1 ; i < y-1 ; i++)
    {
      for(j = 1 ; j < x-1 ; j++)
	{
	  if(pbm[i-1][j] == BLACK || pbm[i+1][j] == BLACK  || pbm[i][j+1] == BLACK  || pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
	  else data[i][j] = WHITE;
	}
    }
  i = 0;/*上辺*/
  for(j = 1 ; j < x-1 ; j++)
    {
      if(pbm[i][j] == BLACK || pbm[i+1][j] == BLACK  || pbm[i][j+1] == BLACK  || pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }
  
  i = y-1;/*under*/
  for(j = 1 ; j < x-1 ; j++)
    {
      if(pbm[i][j] == BLACK || pbm[i-1][j] == BLACK  || pbm[i][j+1] == BLACK  || pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }

  j = x - 1;/*right*/
  for(i = 1 ; i < y-1 ; i++)
    {
      if(pbm[i-1][j] == BLACK || pbm[i][j] == BLACK  || pbm[i][j-1] || pbm[i+1][j] == BLACK)data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }

  j = 0;/*left */
   for(i = 1 ; i < y-1 ; i++)
    {
      if(pbm[i-1][j] == BLACK || pbm[i][j] == BLACK  || pbm[i][j+1] || pbm[i+1][j] == BLACK)data[i][j] = BLACK;
      else data[i][j] = WHITE;
    }
   
  /*courner*/
   i = 0;
   j = 0;
   if(pbm[i+1][j] == BLACK || pbm[i][j] == BLACK  || pbm[i][j+1] == BLACK) data[i][j] = BLACK;
   else data[i][j] = WHITE;
   
   i = 0;
   j = x - 1;
   if(pbm[i][j-1] == BLACK || pbm[i][j] == BLACK  || pbm[i+1][j] == BLACK) data[i][j] = BLACK;
   else data[i][j] = WHITE;
   
   i = y -1;
   j = 0;
   if(pbm[i-1][j] == BLACK || pbm[i][j] == BLACK  || pbm[i][j+1] == BLACK) data[i][j] = BLACK;
  else data[i][j] = WHITE;
   
   i = y - 1;
   j = x - 1;
   if(pbm[i-1][j] == BLACK || pbm[i][j] == BLACK || pbm[i][j-1] == BLACK ) data[i][j] = BLACK;
   else data[i][j] = WHITE;
   
   
   return data;
}

