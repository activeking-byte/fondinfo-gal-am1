/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, lcorr, lmax, inizio;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   lmax = 1;
   inizio = 0;
   lcorr = 1;                       /* V[0] apre la prima corsa */
   for (i = 1; i < n; i++)
   {
      if (V[i] > V[i - 1])
         lcorr++;
      else
         lcorr = 1;
      if (lcorr > lmax)            /* stretto: a parita' resta la prima */
      {
         lmax = lcorr;
         inizio = i - lcorr + 1;
      }
   }
   printf("lunghezza %d, da posizione %d\n", lmax, inizio);
   return 0;
}
/*@end*/
