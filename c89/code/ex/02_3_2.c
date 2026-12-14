/*@snip main*/
#include <stdio.h>
int main()
{
   double x;

   scanf("%lf", &x);               /* x >= 0 */
   printf("%d\n", (int) (x + 0.5)); /* il cast tronca: +0.5 lo fa arrotondare */
   return 0;
}
/*@end*/
