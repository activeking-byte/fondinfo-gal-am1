/*@snip main*/
#include <stdio.h>
int main()
{
   char Testo[] = "tratreorenonpartiresenonintreno";
   char Parola[] = "treno";
   int i, n, cont;    /* n: caratteri iniziali di Parola gia' trovati in ordine */

   n = 0;
   cont = 0;
   for (i = 0; Testo[i] != '\0'; i++)
      if (Testo[i] == Parola[n])      /* e' il prossimo carattere atteso? */
      {
         n++;
         if (Parola[n] == '\0')       /* parola completata */
         {
            cont++;
            n = 0;
         }
      }
      /* altrimenti n resta invariato: nessun vincolo di consecutivita' */
   printf("%d\n", cont);
   return 0;
}
/*@end*/
