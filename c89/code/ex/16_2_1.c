#include <stdio.h>

/*@snip main*/
/* Somma delle cifre decimali di n, con n >= 0 */
int SommaCifre(int n)
{
   if (n < 10)
      return n;                        /* una cifra: e' la somma */
   return SommaCifre(n / 10) + n % 10; /* cifre tranne l'ultima, poi l'ultima */
}
/*@end*/

int main(void)
{
   int n;
   scanf("%d", &n);
   printf("%d\n", SommaCifre(n));
   return 0;
}
