#include <stdio.h>

/*@snip main*/
/* Coppie di cifre adiacenti uguali di n (n >= 0) in base b (2..10) */
int Coppie(int n, int b)
{
   if (n < b)
      return 0;                       /* una cifra: nessuna coppia */
   if (n % b == (n / b) % b)          /* ultima == penultima */
      return 1 + Coppie(n / b, b);
   return Coppie(n / b, b);
}
/*@end*/

int main(void)
{
   int n, b;
   scanf("%d %d", &n, &b);
   printf("%d\n", Coppie(n, b));
   return 0;
}
