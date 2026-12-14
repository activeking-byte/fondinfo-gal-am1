/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int i;

   f = fopen("quadrati.txt", "w");  /* "w": crea il file, o lo svuota se c'e' */
   if (f == NULL)
   {
      printf("impossibile creare quadrati.txt\n");
      return 1;
   }
   for (i = 1; i <= 5; i++)
      fprintf(f, "%d %d\n", i, i * i);   /* come printf, ma nel file */
   fclose(f);
   printf("scritto quadrati.txt\n");
   return 0;
}
/*@end*/
