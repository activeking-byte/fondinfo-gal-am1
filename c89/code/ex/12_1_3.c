#include <stdio.h>

/*@snip main*/
int Potenza(int base, int n)
{
   int i, p;

   p = 1;                  /* base elevata a 0 */
   for (i = 1; i <= n; i++)
      p = p * base;
   return p;
}
/*@end*/

int main()
{
   int b, n;

   scanf("%d %d", &b, &n);
   printf("%d\n", Potenza(b, n));
   return 0;
}
