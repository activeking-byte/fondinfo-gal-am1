/*@snip main*/
#include <stdio.h>
int main()
{
   int n, cifre;

   scanf("%d", &n);                /* n >= 0 */
   cifre = 0;
   do                              /* stesso ciclo di 1.1, senza stampa */
   {
      cifre++;
      n = n / 10;
   } while (n > 0);
   printf("cifre: %d\n", cifre);
   return 0;
}
/*@end*/
