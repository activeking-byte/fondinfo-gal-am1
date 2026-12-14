/*@snip main*/
#include <stdio.h>
int main()
{
   int n, d;

   scanf("%d", &n);
   for (d = 1; d <= n; d++)        /* ogni candidato da 1 a n */
      if (n % d == 0)
         printf("%d\n", d);
   return 0;
}
/*@end*/
