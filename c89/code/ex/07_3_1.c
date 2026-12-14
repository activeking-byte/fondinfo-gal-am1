/*@snip main*/
#include <stdio.h>
int main()
{
   int n, b, p;

   scanf("%d%d", &n, &b);          /* n >= 0, 2 <= b <= 10 */
   p = 1;
   while (p * b <= n)              /* p: massima potenza di b che non supera n */
      p = p * b;
   while (p > 0)                   /* una cifra per ogni potenza, zeri compresi */
   {
      printf("%d", n / p);
      n = n % p;
      p = p / b;
   }
   printf("\n");
   return 0;
}
/*@end*/
