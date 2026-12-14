/*@snip main*/
#include <stdio.h>
#define EPS 1e-9
int main()
{
   double a, b, c, d;

   scanf("%lf%lf%lf", &a, &b, &c); /* a diverso da 0 */
   d = b * b - 4 * a * c;
   if (d > EPS)
      printf("2\n");
   else if (d >= -EPS)             /* -EPS <= d <= EPS: lo trattiamo come 0 */
      printf("1\n");
   else
      printf("0\n");
   return 0;
}
/*@end*/
