/*@snip main*/
#include <stdio.h>
int main()
{
   int M[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
   int k, i, somma;

   scanf("%d", &k);
   somma = 0;
   for (i = 0; i < 3; i++)
      somma = somma + M[i][k];
   printf("%d\n", somma);
   return 0;
}
/*@end*/
