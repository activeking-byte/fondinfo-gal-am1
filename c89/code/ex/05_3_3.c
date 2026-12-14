/*@snip main*/
#include <stdio.h>
int main()
{
   int n, a, b, k;

   scanf("%d", &n);
   a = n;
   b = 1;
   k = 0;
   do
   {
      a = a - b;
      b = b + 2;
      k++;
      printf("%d %d\n", a, b);
   } while (a > 0);
   printf("%d\n", k);
   return 0;
}
/*@end*/
