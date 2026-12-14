/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *fin, *fout;
   int x, letti, copiati;

   fin = fopen("numeri.txt", "r");
   if (fin == NULL)
   {
      printf("impossibile aprire numeri.txt\n");
      return 1;
   }
   fout = fopen("pari.txt", "w");
   if (fout == NULL)
   {
      printf("impossibile creare pari.txt\n");
      fclose(fin);                  /* il primo file era aperto: lo chiudo */
      return 1;
   }
   letti = 0;
   copiati = 0;
   while (fscanf(fin, "%d", &x) == 1)
   {
      letti++;
      if (x % 2 == 0)
      {
         fprintf(fout, "%d\n", x);
         copiati++;
      }
   }
   fclose(fin);
   fclose(fout);
   printf("copiati %d su %d\n", copiati, letti);
   return 0;
}
/*@end*/
