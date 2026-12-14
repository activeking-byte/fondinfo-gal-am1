/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j, somma;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   for (j = 0; j < c; j++)          /* esterno sulle colonne */
   {
      somma = 0;
      for (i = 0; i < r; i++)
         somma = somma + M[i][j];   /* la riga resta il primo indice */
      printf("colonna %d: %d\n", j, somma);
   }
   return 0;
}
/*@end*/
