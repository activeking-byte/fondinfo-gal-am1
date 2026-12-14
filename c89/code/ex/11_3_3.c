/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j, posmax, posprec, ok;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   posprec = -1;                     /* la riga 0 non ha vincoli */
   ok = 1;
   for (i = 0; i < r && ok; i++)
   {
      posmax = 0;                    /* posizione del massimo della riga i */
      for (j = 1; j < c; j++)
         if (M[i][j] > M[i][posmax])
            posmax = j;
      if (posmax <= posprec)
         ok = 0;
      posprec = posmax;
   }
   printf("%d\n", ok);
   return 0;
}
/*@end*/
