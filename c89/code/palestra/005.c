/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);
   if (n < 0)
      n = n + 256;
   printf("%d\n", n);
   return 0;
}
/*@end*/
