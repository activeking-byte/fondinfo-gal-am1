/*@snip main*/
#include <stdio.h>
int main()
{
   int m, n;

   scanf("%d%d", &m, &n);          /* m, n > 0 */
   while (m != n)                  /* il maggiore perde il minore */
   {
      if (m > n)
         m = m - n;
      else
         n = n - m;
   }
   printf("MCD = %d\n", m);
   return 0;
}
/*@end*/
