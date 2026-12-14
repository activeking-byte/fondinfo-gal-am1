/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int A[DIM], B[DIM];
   int n, i, sx, dx;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   for (i = 0; i < n; i++)
   {
      sx = (i == 0) || (A[i] > A[i - 1]);       /* senza vicino: va bene */
      dx = (i == n - 1) || (A[i] > A[i + 1]);
      if (sx && dx)
         B[i] = A[i];
      else
         B[i] = 0;
   }
   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", B[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
