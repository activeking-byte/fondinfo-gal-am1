/*@snip main*/
#include <stdio.h>
int main()
{
   int m, n;

   scanf("%d %d", &m, &n);
   while (m >= n)
      m = m - n;
   printf("%d\n", m);
   return 0;
}
/*@end*/
