/*@snip main*/
#include <stdio.h>
int main()
{
   int h, m, d, t;

   scanf("%d %d %d", &h, &m, &d);
   t = h * 60 + m + d;
   printf("%d %d\n", t / 60 % 24, t % 60);
   return 0;
}
/*@end*/
