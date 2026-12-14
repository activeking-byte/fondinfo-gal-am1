/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b, c, d, num, den, x, y, r, mcd;

   scanf("%d %d %d %d", &a, &b, &c, &d);
   num = a * d + c * b;             /* a/b + c/d con denominatore comune b * d */
   den = b * d;
   x = num;
   y = den;
   while (y != 0)
   {
      r = x % y;
      x = y;
      y = r;
   }
   mcd = x;
   num = num / mcd;
   den = den / mcd;
   if (den == 1)
      printf("%d\n", num);
   else
      printf("%d/%d\n", num, den);
   return 0;
}
/*@end*/
