/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, j, imin, t, k, trovato;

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

   trovato = 0;
   k = 1;                           /* lunghezza del gruppo di uguali che finisce in V[i - 1] */
   for (i = 1; i <= n; i++)
   {
      if (i < n && V[i] == V[i - 1])
         k++;
      else
      {
         if (k >= 2)
         {
            printf("%d: %d\n", V[i - 1], k);
            trovato = 1;
         }
         k = 1;
      }
   }
   if (!trovato)
      printf("nessun duplicato\n");
   return 0;
}
/*@end*/
