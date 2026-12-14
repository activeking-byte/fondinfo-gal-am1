/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

/* Nuovo array dinamico con i soli pari di V, nell'ordine;
   in *pm la sua lunghezza. NULL se non ci sono pari. */
int *CopiaPari(int V[], int n, int *pm)
{
   int *P, i, j, m;
   m = 0;
   for (i = 0; i < n; i++)         /* prima si contano... */
      if (V[i] % 2 == 0)
         m++;
   *pm = m;
   if (m == 0)
      return NULL;
   P = malloc(m * sizeof(int));    /* ...poi si alloca la misura esatta */
   if (P == NULL)
   {
      *pm = 0;
      return NULL;
   }
   j = 0;
   for (i = 0; i < n; i++)         /* copia selettiva con due indici */
      if (V[i] % 2 == 0)
      {
         P[j] = V[i];
         j++;
      }
   return P;
}

int main(void)
{
   int *V, *P, n, m, i;
   scanf("%d", &n);
   V = malloc(n * sizeof(int));
   if (V == NULL)
      return 0;
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   P = CopiaPari(V, n, &m);
   if (m == 0)
      printf("nessun pari\n");
   else
   {
      printf("%d", P[0]);
      for (i = 1; i < m; i++)
         printf(" %d", P[i]);
      printf("\n");
   }
   free(V);
   free(P);
   return 0;
}
/*@end*/
