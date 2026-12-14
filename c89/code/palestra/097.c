/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   char riga[82];
   long inizio[101];
   int n, k, i;

   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   n = 0;
   inizio[0] = ftell(f);
   while (n < 100 && fgets(riga, 82, f) != NULL)
   {
      n++;
      inizio[n] = ftell(f);
   }
   /* inizio[i] e' la posizione in cui comincia la riga i (da 0) */
   printf("righe %d\n", n);
   scanf("%d", &k);
   while (k != 0)
   {
      if (k < 1 || k > n)
         printf("%d: inesistente\n", k);
      else
      {
         fseek(f, inizio[k - 1], SEEK_SET);
         fgets(riga, 82, f);
         i = 0;
         while (riga[i] != '\0' && riga[i] != '\n')
            i++;
         riga[i] = '\0';
         printf("%d: %s\n", k, riga);
      }
      scanf("%d", &k);
   }
   fclose(f);
   return 0;
}
/*@end*/
