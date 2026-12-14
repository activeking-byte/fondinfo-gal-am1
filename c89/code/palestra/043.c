/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM], C[10], r, c, i, j, d, dmax;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);
   for (i = 0; i < r; i++)
   {
      for (d = 0; d < 10; d++)
         C[d] = 0;
      for (j = 0; j < c; j++)
         C[M[i][j]]++;
      dmax = 0;
      for (d = 1; d < 10; d++)
         if (C[d] > C[dmax])
            dmax = d;
      printf("%d\n", dmax);
   }
   return 0;
}
/*@end*/
