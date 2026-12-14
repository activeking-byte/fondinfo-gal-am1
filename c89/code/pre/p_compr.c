/*@snip main*/
#include <stdio.h>
int main()
{
   char nuovo, corr;
   int cont;

   scanf(" %c", &nuovo);           /* lo spazio salta spazi e a capo */
   corr = nuovo;
   cont = 0;
   while (nuovo >= 'a' && nuovo <= 'z')
   {
      if (nuovo == corr)
         cont++;
      else
      {
         printf("%c", corr);
         if (cont > 1)
            printf("%d", cont);
         corr = nuovo;
         cont = 1;
      }
      scanf(" %c", &nuovo);
   }
   if (cont > 0)                    /* l'ultima corsa non e' ancora stampata */
   {
      printf("%c", corr);
      if (cont > 1)
         printf("%d", cont);
   }
   printf("\n");
   return 0;
}
/*@end*/
