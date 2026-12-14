/*@snip main*/
#include <stdio.h>
int main()
{
   int n, i, a, b, c;

   scanf("%d", &n);
   a = 1;
   b = 1;
   for (i = 3; i <= n; i++)
   {
      c = a + b;
      a = b;
      b = c;
   }
   printf("%d\n", b);
   return 0;
}
/*@end*/
