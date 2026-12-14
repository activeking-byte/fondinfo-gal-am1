/*@snip main*/
#include <stdio.h>
int main()
{
   int x, max;

   scanf("%d", &x);
   max = x;                           /* il primo dato e' il massimo finora */
   scanf("%d", &x);
   if (x > max)
      max = x;
   scanf("%d", &x);
   if (x > max)
      max = x;
   printf("%d\n", max);
   return 0;
}
/*@end*/
