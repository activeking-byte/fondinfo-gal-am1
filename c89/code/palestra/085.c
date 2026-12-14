/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int x, riga, somma, c;

   f = fopen("numeri.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire numeri.txt\n");
      return 1;
   }
   riga = 1;
   somma = 0;
   while (fscanf(f, "%d", &x) == 1)
   {
      somma += x;
      c = fgetc(f);
      if (c != ' ')
      {
         /* a capo o fine del file: la riga è finita */
         printf("riga %d: %d\n", riga, somma);
         riga++;
         somma = 0;
      }
   }
   fclose(f);
   return 0;
}
/*@end*/
