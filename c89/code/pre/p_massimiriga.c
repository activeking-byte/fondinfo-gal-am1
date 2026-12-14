/*@snip main*/
#include <stdio.h>
#define R 3
#define C 5
int main()
{
   int M[R][C] = {{11, 3, 8, 2, 0}, {12, 15, 22, 3, 1}, {3, 2, 12, 16, 50}};
   int i, j, posmax, posprec, ok;

   posprec = -1;                     /* la riga 0 non ha vincoli */
   ok = 1;
   for (i = 0; i < R && ok; i++)
   {
      posmax = 0;                    /* posizione del massimo della riga i */
      for (j = 1; j < C; j++)
         if (M[i][j] > M[i][posmax])
            posmax = j;
      if (posmax <= posprec)
         ok = 0;                     /* condizione violata: ci si ferma */
      posprec = posmax;
   }
   printf("%d\n", ok);
   return 0;
}
/*@end*/
