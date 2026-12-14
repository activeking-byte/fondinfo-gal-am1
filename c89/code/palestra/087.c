/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   char parola[100];
   int x, esito, somma, nnum, npar;

   f = fopen("misto.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire misto.txt\n");
      return 1;
   }
   somma = 0;
   nnum = 0;
   npar = 0;
   while ((esito = fscanf(f, "%d", &x)) != EOF)
   {
      if (esito == 1)
      {
         somma += x;
         nnum++;
      }
      else
      {
         /* non era un numero: fscanf non ha consumato nulla, si toglie la parola */
         fscanf(f, "%99s", parola);
         npar++;
      }
   }
   fclose(f);
   printf("numeri %d, somma %d, parole %d\n", nnum, somma, npar);
   return 0;
}
/*@end*/
