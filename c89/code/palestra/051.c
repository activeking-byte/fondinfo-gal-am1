/*@snip main*/
#include <stdio.h>

void MinMax3(int a, int b, int c, int *pmin, int *pmax)
{
   *pmin = a;
   *pmax = a;
   if (b < *pmin)
      *pmin = b;
   if (b > *pmax)
      *pmax = b;
   if (c < *pmin)
      *pmin = c;
   if (c > *pmax)
      *pmax = c;
}

int main()
{
   int a, b, c, mn, mx;

   scanf("%d %d %d", &a, &b, &c);
   MinMax3(a, b, c, &mn, &mx);
   printf("%d %d %d\n", mn, mx, mx - mn);
   return 0;
}
/*@end*/
