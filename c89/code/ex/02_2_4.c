/*@snip main*/
#include <stdio.h>
int main()
{
   int n, c, d, u;

   scanf("%d", &n);                /* 100 <= n <= 999 */
   c = n / 100;
   d = n / 10 % 10;                /* toglie le unità, poi tiene l'ultima cifra */
   u = n % 10;
   printf("%d %d %d somma %d\n", c, d, u, c + d + u);
   return 0;
}
/*@end*/
