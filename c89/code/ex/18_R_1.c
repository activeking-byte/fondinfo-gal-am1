/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

void Ordina(int V[], int n)
{
   int i, j, m, t;

   for (i = 0; i < n - 1; i++)
   {
      m = i;                        /* posizione del minimo di V[i..n-1] */
      for (j = i + 1; j < n; j++)
         if (V[j] < V[m])
            m = j;
      t = V[i];
      V[i] = V[m];
      V[m] = t;
   }
}

int main()
{
   int *V;
   int n, i, distinti, corsa, maxcorsa, moda;

   scanf("%d", &n);
   if (n == 0)
   {
      printf("distinti: 0\n");
      return 0;
   }
   V = malloc(n * sizeof(int));
   if (V == NULL)
      return 1;
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   Ordina(V, n);
   distinti = 1;                    /* V[0] apre la prima corsa */
   corsa = 1;
   maxcorsa = 1;
   moda = V[0];
   for (i = 1; i < n; i++)
   {
      if (V[i] == V[i - 1])         /* confronto con il precedente */
         corsa++;
      else
      {
         distinti++;
         corsa = 1;
      }
      if (corsa > maxcorsa)         /* > e non >=: a parita' resta il minore */
      {
         maxcorsa = corsa;
         moda = V[i];
      }
   }
   printf("distinti: %d\n", distinti);
   printf("moda: %d\n", moda);
   free(V);
   return 0;
}
/*@end*/
