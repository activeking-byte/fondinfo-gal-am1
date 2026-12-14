/*@snip main*/
#include <stdio.h>
#define DIM 50
int main()
{
   int P[DIM], N[DIM], n, i, j, imax, t;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
   {
      scanf("%d", &P[i]);
      N[i] = i + 1;
   }
   for (i = 0; i < n - 1; i++)
   {
      imax = i;
      for (j = i + 1; j < n; j++)
         if (P[j] > P[imax])
            imax = j;
      t = P[i];
      P[i] = P[imax];
      P[imax] = t;
      t = N[i];
      N[i] = N[imax];
      N[imax] = t;
   }
   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", N[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
