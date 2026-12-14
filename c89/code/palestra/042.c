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
   for (j = 0; j < c; j++)
   {
      for (i = r - 1; i >= 0; i--)
      {
         printf("%d", M[i][j]);
         if (i > 0)
            printf(" ");
      }
      printf("\n");
   }
   return 0;
}
/*@end*/
