/*@snip main*/
#include <stdio.h>
#define R 3
#define C 5
int main()
{
   int M[R][C] = {{3, 8, 1, 3, 5}, {2, 3, 3, 9, 1}, {4, 7, 2, 3, 3}};
   int i, j, k, presente, inTutte, trovato;

   trovato = 0;
   for (i = 0; i < R && !trovato; i++)          /* candidato M[i][0] */
   {
      inTutte = 1;
      for (j = 1; j < C && inTutte; j++)        /* per ogni altra colonna j... */
      {
         presente = 0;
         for (k = 0; k < R && !presente; k++)   /* ...esiste una riga k che lo contiene? */
            if (M[k][j] == M[i][0])
               presente = 1;
         if (!presente)
            inTutte = 0;
      }
      if (inTutte)
      {
         trovato = 1;
         printf("comune a tutte le colonne: %d\n", M[i][0]);
      }
   }
   if (!trovato)
      printf("nessun valore comune\n");
   return 0;
}
/*@end*/
