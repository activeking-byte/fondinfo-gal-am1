/*@snip main*/
#include <stdio.h>
#define MAXRIGA 102                 /* 100 caratteri + '\n' + '\0' */

int main()
{
   FILE *f;
   char riga[MAXRIGA];
   char iniziale;

   scanf("%c", &iniziale);
   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   while (fgets(riga, MAXRIGA, f) != NULL)
      if (riga[0] == iniziale)
         printf("%s", riga);        /* la riga contiene gia' il suo '\n' */
   fclose(f);
   return 0;
}
/*@end*/
