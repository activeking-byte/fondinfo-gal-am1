/*@snip main*/
#include <stdio.h>
int main()
{
   int n, p, cand, max;

   scanf("%d", &n);
   max = 0;
   p = 1;
   while (p <= n)
   {
      cand = n / (p * 10) * p + n % p;
      if (cand > max)
         max = cand;
      p = p * 10;
   }
   printf("%d\n", max);
   return 0;
}
/*@end*/
