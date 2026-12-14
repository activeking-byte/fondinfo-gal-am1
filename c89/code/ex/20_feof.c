/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int n, q, conta, somma;

   f = fopen("quadrati.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire quadrati.txt\n");
      return 1;
   }
   conta = 0;
   somma = 0;
   while (!feof(f))                 /* SBAGLIATO: feof guarda il passato */
   {
      fscanf(f, "%d %d", &n, &q);
      conta++;
      somma = somma + q;
   }
   fclose(f);
   printf("righe lette: %d, somma dei quadrati: %d\n", conta, somma);
   return 0;
}
/*@end*/
