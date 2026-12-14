/*@snip main*/
#include <stdio.h>
int main()
{
   int x, pos, neg;

   pos = 0;
   neg = 0;
   scanf("%d", &x);
   while (x != 0)
   {
      if (x > 0)
         pos = pos + x;
      else
         neg = neg + x;
      scanf("%d", &x);
   }
   printf("%d %d\n", pos, neg);
   return 0;
}
/*@end*/
