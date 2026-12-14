/*@snip main*/
#include <stdio.h>
int main()
{
   int M[3][3];
   int i, j, somma;

   for (i = 0; i < 3; i++)
      for (j = 0; j < 3; j++)
         scanf("%d", &M[i][j]);
   somma = 0;
   for (i = 0; i < 3; i++)
      somma = somma + M[i][i];
   printf("%d\n", somma);
   return 0;
}
/*@end*/
