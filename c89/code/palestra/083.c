/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *in, *out;
   char riga[100];
   int n;

   in = fopen("testo.txt", "r");
   if (in == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   out = fopen("numerato.txt", "w");
   if (out == NULL)
   {
      printf("impossibile creare numerato.txt\n");
      fclose(in);
      return 1;
   }
   n = 0;
   while (fgets(riga, 100, in) != NULL)
   {
      n++;
      fprintf(out, "%d: ", n);
      fputs(riga, out);
   }
   fclose(in);
   fclose(out);
   printf("righe %d\n", n);
   return 0;
}
/*@end*/
