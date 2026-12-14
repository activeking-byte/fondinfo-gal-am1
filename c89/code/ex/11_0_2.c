/*@snip main*/
#include <stdio.h>
int main()
{
   int M[2][3];
   int i, j;

   for (i = 0; i < 2; i++)
      for (j = 0; j < 3; j++)
         scanf("%d", &M[i][j]);
   printf("%d\n", M[1][0]);
   return 0;
}
/*@end*/
