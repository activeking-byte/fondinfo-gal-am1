/*@snip main*/
#include <stdio.h>
int main()
{
   int x, g, i, a, v;

   scanf("%d%d", &x, &g);          /* g >= 0: seguono g + 1 coefficienti */
   v = 0;
   for (i = 0; i <= g; i++)
   {
      scanf("%d", &a);
      v = v * x + a;               /* come in 1.5, con x al posto di 10 */
   }
   printf("p(%d) = %d\n", x, v);
   return 0;
}
/*@end*/
