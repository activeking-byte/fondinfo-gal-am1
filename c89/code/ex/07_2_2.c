/*@snip main*/
#include <stdio.h>
int main()
{
   int n, b;

   scanf("%d%d", &n, &b);          /* n >= 0, 2 <= b <= 10 */
   do
   {
      printf("%d", n % b);         /* 1.1 con b al posto di 10 */
      n = n / b;
   } while (n > 0);
   printf("\n");
   return 0;
}
/*@end*/
