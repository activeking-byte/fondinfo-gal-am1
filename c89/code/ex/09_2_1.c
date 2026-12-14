/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, j, imin, t;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   for (i = 0; i < n - 1; i++)
   {
      imin = i;                     /* 1.1 con k = i */
      for (j = i + 1; j < n; j++)
         if (V[j] < V[imin])
            imin = j;
      t = V[i];                     /* 1.2 con p = i, q = imin */
      V[i] = V[imin];
      V[imin] = t;
   }

   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
