#include <stdio.h>

/*@snip main*/
/* Somma dei numeri da 1 a n, con n >= 0 */
int Somma(int n)
{
   if (n == 0)
      return 0;                  /* caso base: la somma di nessun numero */
   return Somma(n - 1) + n;      /* 1 + ... + (n-1), poi si aggiunge n */
}
/*@end*/

int main(void)
{
   int n;
   scanf("%d", &n);
   printf("%d\n", Somma(n));
   return 0;
}
