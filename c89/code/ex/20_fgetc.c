/*@snip main*/
#include <stdio.h>

int main()
{
   FILE *f;
   int c;                           /* int, non char: deve poter valere EOF */
   int caratteri, righe;

   f = fopen("testo.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire testo.txt\n");
      return 1;
   }
   caratteri = 0;
   righe = 0;
   while ((c = fgetc(f)) != EOF)
   {
      caratteri++;
      if (c == '\n')                /* anche l'a capo e' un carattere */
         righe++;
   }
   fclose(f);
   printf("caratteri: %d, righe: %d\n", caratteri, righe);
   return 0;
}
/*@end*/
