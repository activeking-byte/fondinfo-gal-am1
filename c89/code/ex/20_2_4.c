/*@snip main*/
#include <stdio.h>
#include <string.h>
#define MAXRIGA 102                 /* 100 caratteri + '\n' + '\0' */

int main()
{
   FILE *f;
   char riga[MAXRIGA], lunga[MAXRIGA];
   int n, len, maxlen;

   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   n = 0;
   maxlen = -1;                     /* qualunque riga, anche vuota, lo supera */
   while (fgets(riga, MAXRIGA, f) != NULL)
   {
      n++;
      len = strlen(riga);
      if (len > 0 && riga[len - 1] == '\n')
      {
         riga[len - 1] = '\0';
         len--;
      }
      if (len > maxlen)             /* > e non >=: a parita' resta la prima */
      {
         maxlen = len;
         strcpy(lunga, riga);
      }
   }
   fclose(f);
   printf("righe: %d\n", n);
   if (n > 0)
      printf("piu' lunga: %s\n", lunga);
   return 0;
}
/*@end*/
