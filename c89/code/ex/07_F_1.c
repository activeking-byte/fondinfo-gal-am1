/*@snip main*/
#include <stdio.h>
int main()
{
   char c, corr;
   int rip, aperta, i;

   aperta = 0;                     /* nessuna lettera in attesa di essere stampata */
   corr = ' ';
   rip = 0;                        /* numero costruito con le cifre lette dopo corr */
   scanf(" %c", &c);               /* lo spazio salta spazi e a capo */
   while ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
   {
      if (c >= '0' && c <= '9')
         rip = rip * 10 + (c - '0');   /* come in 1.5: una cifra in piu' a destra */
      else
      {
         if (aperta)               /* chiude il gruppo precedente */
         {
            if (rip == 0)
               rip = 1;            /* nessuna cifra: una sola volta */
            for (i = 0; i < rip; i++)
               printf("%c", corr);
         }
         corr = c;
         rip = 0;
         aperta = 1;
      }
      scanf(" %c", &c);
   }
   if (aperta)                     /* l'ultimo gruppo non e' ancora stampato */
   {
      if (rip == 0)
         rip = 1;
      for (i = 0; i < rip; i++)
         printf("%c", corr);
   }
   printf("\n");
   return 0;
}
/*@end*/
