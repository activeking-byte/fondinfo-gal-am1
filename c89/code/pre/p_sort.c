/*@snip main*/
#include <stdio.h>
#define N 7
int main()
{
   int V[N] = {5, -1, 9, 3, 3, 0, 2};
   int W[N];
   int i, j, imin, t, scambi, fine;

   for (i = 0; i < N; i++)
      W[i] = V[i];

   /* selection sort su V: a ogni passo il minimo del resto va in posizione i */
   for (i = 0; i < N - 1; i++)
   {
      imin = i;
      for (j = i + 1; j < N; j++)
         if (V[j] < V[imin])
            imin = j;
      t = V[i];
      V[i] = V[imin];
      V[imin] = t;
   }

   /* bubble sort su W: si scambiano le coppie adiacenti fuori ordine,
      finche' un passaggio non scambia nulla */
   fine = N;
   do
   {
      scambi = 0;
      for (i = 0; i < fine - 1; i++)
         if (W[i] > W[i + 1])
         {
            t = W[i];
            W[i] = W[i + 1];
            W[i + 1] = t;
            scambi = 1;
         }
      fine--;                       /* l'ultimo e' gia' al suo posto */
   } while (scambi);

   for (i = 0; i < N; i++)
      printf("%d ", V[i]);
   printf("| ");
   for (i = 0; i < N; i++)
      printf("%d ", W[i]);
   printf("\n");
   return 0;
}
/*@end*/
