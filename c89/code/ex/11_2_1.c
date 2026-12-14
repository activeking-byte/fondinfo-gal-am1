/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j, somma, smax, rmax;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   smax = 0;
   rmax = 0;
   for (i = 0; i < r; i++)
   {
      somma = 0;                    /* somma della riga i, come in 1.2 */
      for (j = 0; j < c; j++)
         somma = somma + M[i][j];
      if (i == 0 || somma > smax)   /* la riga 0 e' lo stato iniziale */
      {
         smax = somma;
         rmax = i;
      }
   }
   printf("riga %d, somma %d\n", rmax, smax);
   return 0;
}
/*@end*/
