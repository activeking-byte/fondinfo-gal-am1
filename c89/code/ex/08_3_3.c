/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, j, cont, best, vbest;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   best = 0;
   vbest = V[0];
   for (i = 0; i < n; i++)
   {
      cont = 0;                     /* occorrenze di V[i] in tutto l'array */
      for (j = 0; j < n; j++)
         if (V[j] == V[i])
            cont++;
      if (cont > best)              /* stretto: a parita' vince il primo */
      {
         best = cont;
         vbest = V[i];
      }
   }
   printf("valore %d, occorrenze %d\n", vbest, best);
   return 0;
}
/*@end*/
