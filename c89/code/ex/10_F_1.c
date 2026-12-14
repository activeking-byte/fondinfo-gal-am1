/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char T1[DIM], T2[DIM], S[DIM];
   int i, j, k, lmax, imax;

   scanf("%99s%99s", T1, T2);
   lmax = 0;
   imax = 0;
   for (i = 0; T1[i] != '\0'; i++)          /* partenza nel primo testo */
      for (j = 0; T2[j] != '\0'; j++)       /* partenza nel secondo */
      {
         k = 0;                             /* prefisso comune (2.3) */
         while (T1[i + k] != '\0' && T1[i + k] == T2[j + k])
            k++;       /* se T2 finisce, T2[j+k] e' '\0' e differisce */
         if (k > lmax)                      /* stretto: vince la prima */
         {
            lmax = k;
            imax = i;
         }
      }
   for (k = 0; k < lmax; k++)               /* copia, come in 1.4 */
      S[k] = T1[imax + k];
   S[lmax] = '\0';
   printf("[%s]\n", S);
   return 0;
}
/*@end*/
