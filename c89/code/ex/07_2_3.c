/*@snip main*/
#include <stdio.h>
int main()
{
   int m, n, r;

   scanf("%d%d", &m, &n);          /* m, n > 0 */
   while (m % n != 0)
   {
      r = m % n;                   /* tutte le sottrazioni di n da m in un colpo */
      m = n;
      n = r;
   }
   printf("MCD = %d\n", n);
   return 0;
}
/*@end*/
