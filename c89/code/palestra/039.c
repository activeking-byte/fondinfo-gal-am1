/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM], r, c, i, j;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);
   printf("%d %d %d %d\n", M[0][0], M[0][c - 1], M[r - 1][0], M[r - 1][c - 1]);
   return 0;
}
/*@end*/
