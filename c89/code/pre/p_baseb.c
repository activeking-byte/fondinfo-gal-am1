/*@snip main*/
#include <stdio.h>
#define BASE 7
int main()
{
   int n, p;

   scanf("%d", &n);                /* n > 0 */
   p = 1;
   while (p * BASE <= n)           /* p: massima potenza di BASE che non supera n */
      p = p * BASE;
   while (p > 0)                   /* una cifra per ogni potenza, zeri compresi */
   {
      printf("%d", n / p);
      n = n % p;
      p = p / BASE;
   }
   printf("\n");
   return 0;
}
/*@end*/
