/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM], n, i, j, ok;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      for (j = 0; j < n; j++)
         scanf("%d", &M[i][j]);
   ok = 1;
   for (i = 1; i < n; i++)
      for (j = 0; j < i; j++)
         if (M[i][j] != 0)
            ok = 0;
   if (ok)
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
