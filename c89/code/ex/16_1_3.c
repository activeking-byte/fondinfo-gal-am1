#include <stdio.h>

/*@snip main*/
/* Numero di cifre decimali di n, con n >= 0 */
int NumCifre(int n)
{
   if (n < 10)
      return 1;                  /* 0..9: una cifra (anche lo zero) */
   return 1 + NumCifre(n / 10);  /* n / 10 ha una cifra in meno */
}
/*@end*/

int main(void)
{
   int n;
   scanf("%d", &n);
   printf("%d\n", NumCifre(n));
   return 0;
}
