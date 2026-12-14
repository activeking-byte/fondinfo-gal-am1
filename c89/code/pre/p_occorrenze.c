/*@snip main*/
#include <stdio.h>
#define R 3
#define C 5
int main()
{
   int M[R][C] = {{3, 8, 1, 3, 5}, {2, 3, 3, 9, 1}, {4, 7, 2, 3, 3}};
   int i, j, n, occ;

   scanf("%d", &n);
   for (i = 0; i < R; i++)
   {
      occ = 0;                    /* il contatore riparte a ogni riga */
      for (j = 0; j < C; j++)
         if (M[i][j] == n)
            occ++;
      printf("riga %d: %d\n", i, occ);
   }
   return 0;
}
/*@end*/
