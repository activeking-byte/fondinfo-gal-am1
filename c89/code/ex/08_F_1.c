/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, j, cont, stampati, d;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   /* prima riga: valori con una sola occorrenza (conteggio di 3.3) */
   stampati = 0;
   for (i = 0; i < n; i++)
   {
      cont = 0;
      for (j = 0; j < n; j++)
         if (V[j] == V[i])
            cont++;
      if (cont == 1)
      {
         if (stampati > 0)          /* spazio solo dopo il primo stampato */
            printf(" ");
         printf("%d", V[i]);
         stampati++;
      }
   }
   if (stampati == 0)
      printf("nessuno");
   printf("\n");

   /* seconda riga: V[i] e' nuovo se non compare in V[0..i-1] (ricerca di 1.4) */
   d = 0;
   for (i = 0; i < n; i++)
   {
      j = 0;
      while (j < i && V[j] != V[i])
         j++;
      if (j == i)
         d++;
   }
   printf("distinti: %d\n", d);
   return 0;
}
/*@end*/
