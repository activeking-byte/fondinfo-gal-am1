#include <stdio.h>
#define MAXR 10
#define C 3

/*@snip main*/
int SommaMatrice(int M[][C], int righe)
{
   int i, j, s;

   s = 0;
   for (i = 0; i < righe; i++)
      for (j = 0; j < C; j++)
         s = s + M[i][j];
   return s;
}
/*@end*/

int main()
{
   int M[MAXR][C];
   int r, i, j;

   scanf("%d", &r);
   for (i = 0; i < r; i++)
      for (j = 0; j < C; j++)
         scanf("%d", &M[i][j]);
   printf("%d\n", SommaMatrice(M, r));
   return 0;
}
