/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100
int main()
{
   char S[DIM];
   int i, j, cont;

   cont = 0;
   scanf("%99s", S);
   while (strcmp(S, "fine") != 0)
   {
      j = 0;                        /* 2.1 sulla parola letta */
      while (S[j] != '\0')
         j++;
      j--;
      i = 0;
      while (i < j && S[i] == S[j])
      {
         i++;
         j--;
      }
      if (i >= j)
         cont++;
      scanf("%99s", S);             /* prossima parola, in fondo al corpo */
   }
   printf("%d\n", cont);
   return 0;
}
/*@end*/
