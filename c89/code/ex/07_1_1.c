/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);                /* n >= 0 */
   do                              /* anche 0 ha una cifra */
   {
      printf("%d\n", n % 10);      /* l'ultima cifra e' il resto per 10 */
      n = n / 10;                  /* toglie l'ultima cifra */
   } while (n > 0);
   return 0;
}
/*@end*/
