/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   char riga[102];

   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   if (fgets(riga, 102, f) == NULL)
      printf("file vuoto\n");
   else
      printf("[%s]\n", riga);
   fclose(f);
   return 0;
}
/*@end*/
