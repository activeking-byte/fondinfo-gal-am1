/*@snip main*/
#include <stdio.h>
int main()
{
   int nuovo, corr, cont;

   corr = 0;                        /* bit della corsa in corso */
   cont = 0;                        /* sua lunghezza (puo' essere 0) */
   do
   {
      scanf("%d", &nuovo);
      if (nuovo == corr)
         cont++;
      else
      {
         printf("%d ", cont);       /* la corsa si chiude: stampala */
         if (nuovo == 0 || nuovo == 1)
         {
            cont = 1;
            corr = nuovo;
         }
      }
   } while (nuovo == 0 || nuovo == 1);
   printf("\n");
   return 0;
}
/*@end*/
