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

   somma = 0;                       /* un solo totale: azzerato fuori da tutto */
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         somma = somma + M[i][j];
   printf("%d\n", somma);
   return 0;
}
/*@end*/
