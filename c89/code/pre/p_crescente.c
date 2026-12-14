/*@snip main*/
#include <stdio.h>
#define L 20
int main()
{
   int A[L] = {1, 0, 3, 4, 5, 2, 7, 8, 9, 10, 11, -12, 13, 14, -15, 16, 17, 18, 19, 15};
   int pmax, pcorr, Lmax, Lcorr, i;

   pmax = 0;  Lmax = 1;    /* migliore sequenza trovata finora */
   pcorr = 0; Lcorr = 1;   /* sequenza attiva: termina nell'ultimo esaminato */
   for (i = 1; i < L; i++)
   {
      if (A[i] > A[i - 1])
      {
         Lcorr++;
         if (Lcorr > Lmax)
         {
            Lmax = Lcorr;
            pmax = pcorr;
         }
      }
      else
      {
         Lcorr = 1;        /* la sequenza attiva riparte da A[i] */
         pcorr = i;
      }
   }
   printf("inizio %d, lunghezza %d\n", pmax, Lmax);
   return 0;
}
/*@end*/
