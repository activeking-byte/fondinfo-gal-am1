/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
   int *V, *nuovo, cap, n, x, i;
   cap = 2;                        /* posti disponibili */
   n = 0;                          /* posti occupati */
   V = malloc(cap * sizeof(int));
   if (V == NULL)
      return 0;
   scanf("%d", &x);
   while (x >= 0)
   {
      if (n == cap)                /* pieno: si passa a un blocco doppio */
      {
         nuovo = malloc(2 * cap * sizeof(int));
         if (nuovo == NULL)
         {
            free(V);
            return 0;
         }
         for (i = 0; i < n; i++)
            nuovo[i] = V[i];
         free(V);                  /* il vecchio blocco non serve piu' */
         V = nuovo;
         cap = 2 * cap;
      }
      V[n] = x;
      n++;
      scanf("%d", &x);
   }
   if (n == 0)
      printf("nessun dato\n");
   else
   {
      printf("%d", V[n - 1]);
      for (i = n - 2; i >= 0; i--)
         printf(" %d", V[i]);
      printf("\n");
   }
   free(V);
   return 0;
}
/*@end*/
