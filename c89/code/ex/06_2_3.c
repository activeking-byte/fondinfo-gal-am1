/*@snip main*/
#include <stdio.h>
int main()
{
   int n, prec, lcorr, lmax;

   lmax = 0;
   lcorr = 0;
   prec = 0;                       /* 0 e' il terminatore: nessun dato e' uguale */
   scanf("%d", &n);
   while (n != 0)
   {
      if (n == prec)
         lcorr++;                  /* la corsa in corso si allunga */
      else
         lcorr = 1;                /* si apre una nuova corsa */
      if (lcorr > lmax)
         lmax = lcorr;
      prec = n;
      scanf("%d", &n);
   }
   printf("corsa massima: %d\n", lmax);
   return 0;
}
/*@end*/
