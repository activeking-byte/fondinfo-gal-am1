/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j, somma;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   for (i = 0; i < r; i++)
   {
      somma = 0;                    /* riparte da zero a ogni riga */
      for (j = 0; j < c; j++)
         somma = somma + M[i][j];
      printf("riga %d: %d\n", i, somma);
   }
   return 0;
}
/*@end*/
