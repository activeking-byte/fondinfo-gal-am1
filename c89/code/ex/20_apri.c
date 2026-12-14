/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;                         /* f non e' il file: e' il "segnalibro" */

   f = fopen("dati.txt", "r");
   if (f == NULL)                   /* l'apertura puo' fallire: va controllata */
   {
      printf("impossibile aprire dati.txt\n");
      return 1;
   }
   printf("dati.txt aperto\n");
   fclose(f);
   return 0;
}
/*@end*/
