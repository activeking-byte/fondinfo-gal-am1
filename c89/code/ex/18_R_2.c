/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int main()
{
   int *M;
   int r, c, i, j, somma, maxsomma, maxriga;

   scanf("%d %d", &r, &c);
   M = malloc(r * c * sizeof(int));    /* r righe da c elementi, una dopo l'altra */
   if (M == NULL)
      return 1;
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i * c + j]);   /* row-major: la riga i comincia in i * c */
   maxriga = 0;
   maxsomma = 0;
   for (i = 0; i < r; i++)
   {
      somma = 0;
      for (j = 0; j < c; j++)
         somma = somma + M[i * c + j];
      if (i == 0 || somma > maxsomma)  /* la prima riga e' il massimo parziale iniziale */
      {
         maxsomma = somma;
         maxriga = i;
      }
   }
   printf("riga %d: %d\n", maxriga, maxsomma);
   free(M);
   return 0;
}
/*@end*/
