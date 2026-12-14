#include <stdio.h>

/*@snip main*/
/* b elevato a e, con e >= 0: b^e = b * b^(e-1) */
int Pot(int b, int e)
{
   if (e == 0)
      return 1;                  /* b^0 = 1 per ogni b */
   return b * Pot(b, e - 1);
}
/*@end*/

int main(void)
{
   int b, e;
   scanf("%d %d", &b, &e);
   printf("%d\n", Pot(b, e));
   return 0;
}
