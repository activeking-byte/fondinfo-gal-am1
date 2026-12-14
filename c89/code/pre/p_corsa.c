/*@snip main*/
#include <stdio.h>
int main()
{
   int n, prec, lcorr, lmax;

   lmax = 0;
   lcorr = 0;
   prec = 0;                       /* nessun dato valido vale 0 */
   scanf("%d", &n);
   while (n != 0)
   {
      if (n == prec)
         lcorr++;                  /* la corsa attiva si allunga */
      else
         lcorr = 1;                /* nuova corsa che parte da n */
      if (lcorr > lmax)
         lmax = lcorr;
      prec = n;
      scanf("%d", &n);
   }
   printf("%d\n", lmax);
   return 0;
}
/*@end*/
