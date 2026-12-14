/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b;

   scanf("%d%d", &a, &b);          /* a >= 0, b > 0 */
   printf("%d %d\n", a / b, a % b);
   return 0;
}
/*@end*/
