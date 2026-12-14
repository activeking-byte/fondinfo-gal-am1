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

   for (i = 0; i < n - 1; i++)      /* ordinamento per selezione, come in 2.1 */
   {
      imin = i;
      for (j = i + 1; j < n; j++)
         if (V[j] < V[imin])
            imin = j;
      t = V[i];
      V[i] = V[imin];
      V[imin] = t;
   }

   if (n % 2 == 1)
      printf("mediana: %d\n", V[n / 2]);
   else
      printf("mediana: %.2f\n", (V[n / 2 - 1] + V[n / 2]) / 2.0);
   return 0;
}
/*@end*/
