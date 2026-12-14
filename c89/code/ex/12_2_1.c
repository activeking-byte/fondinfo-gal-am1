#include <stdio.h>

int Max2(int a, int b)
{
   if (a > b)
      return a;
   return b;
}

/*@snip main*/
int Max3(int a, int b, int c)
{
   return Max2(Max2(a, b), c);
}
/*@end*/

int main()
{
   int x, y, z;

   scanf("%d %d %d", &x, &y, &z);
   printf("%d\n", Max3(x, y, z));
   return 0;
}
