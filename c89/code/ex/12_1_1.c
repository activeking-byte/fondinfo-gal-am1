#include <stdio.h>

/*@snip main*/
int Max2(int a, int b)
{
   if (a > b)
      return a;
   return b;
}
/*@end*/

int main()
{
   int x, y;

   scanf("%d %d", &x, &y);
   printf("%d\n", Max2(x, y));
   return 0;
}
