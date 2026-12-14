/*@snip main*/
#include <stdio.h>
#include <string.h>
#define MAXRIGA 102                 /* 100 caratteri + '\n' + '\0' */

int main()
{
   FILE *f;
   char riga[MAXRIGA];
   int n, len;

   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   n = 0;
   while (fgets(riga, MAXRIGA, f) != NULL)
   {
      n++;
      len = strlen(riga);
      if (len > 0 && riga[len - 1] == '\n')
         riga[len - 1] = '\0';      /* tolgo l'a capo che fgets conserva */
      printf("%d: %s (%d caratteri)\n", n, riga, (int) strlen(riga));
   }
   fclose(f);
   return 0;
}
/*@end*/
