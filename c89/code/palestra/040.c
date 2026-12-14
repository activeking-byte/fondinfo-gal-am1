/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM], r, c, i, j, s;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);
   s = 0;
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         if (i == 0 || i == r - 1 || j == 0 || j == c - 1)
            s = s + M[i][j];
   printf("%d\n", s);
   return 0;
}
/*@end*/
