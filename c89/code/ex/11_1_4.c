/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int n, i, j, d1, d2;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      for (j = 0; j < n; j++)
         scanf("%d", &M[i][j]);

   d1 = 0;
   d2 = 0;
   for (i = 0; i < n; i++)          /* un elemento per riga: un solo ciclo */
   {
      d1 = d1 + M[i][i];
      d2 = d2 + M[i][n - 1 - i];
   }
   printf("diagonale: %d\nantidiagonale: %d\n", d1, d2);
   return 0;
}
/*@end*/
