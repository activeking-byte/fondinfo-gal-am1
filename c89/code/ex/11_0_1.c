/*@snip main*/
#include <stdio.h>
int main()
{
   int M[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
   int i, j;

   scanf("%d %d", &i, &j);
   printf("%d\n", M[i][j]);
   return 0;
}
/*@end*/
