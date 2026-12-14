/*@snip main*/
#include <stdio.h>
int main()
{
   int n, r;

   scanf("%d", &n);                /* n >= 0 */
   r = 0;
   while (n > 0)
   {
      r = r * 10 + n % 10;         /* 1.5: la cifra estratta entra a destra */
      n = n / 10;                  /* 1.1: si passa alla cifra successiva */
   }
   printf("%d\n", r);
   return 0;
}
/*@end*/
