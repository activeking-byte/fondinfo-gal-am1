/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b, c, t;

   scanf("%d%d%d", &a, &b, &c);
   if (a > b)
   {
      t = a;
      a = b;
      b = t;
   }
   if (b > c)                      /* dopo questo scambio c è il massimo */
   {
      t = b;
      b = c;
      c = t;
   }
   if (a > b)                      /* sistema i primi due */
   {
      t = a;
      a = b;
      b = t;
   }
   printf("%d %d %d\n", a, b, c);
   return 0;
}
/*@end*/
