/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char T[DIM], P[DIM];
   int i, n, cont;                  /* n: caratteri di P gia' trovati in ordine */

   scanf("%99s%99s", T, P);
   n = 0;
   cont = 0;
   for (i = 0; T[i] != '\0'; i++)
      if (T[i] == P[n])             /* e' il prossimo carattere atteso? */
      {
         n++;
         if (P[n] == '\0')          /* copia completa */
         {
            cont++;
            n = 0;
         }
      }
   printf("%d\n", cont);
   return 0;
}
/*@end*/
