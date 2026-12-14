/*@snip main*/
#include <stdio.h>
int main()
{
   int M[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
   int k, j, somma;

   scanf("%d", &k);
   somma = 0;
   for (j = 0; j < 3; j++)
      somma = somma + M[k][j];
   printf("%d\n", somma);
   return 0;
}
/*@end*/
