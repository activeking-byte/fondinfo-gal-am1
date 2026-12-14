/*@snip main*/
#include <stdio.h>
int main()
{
   int n, somma;

   somma = 0;                      /* problema vuoto: somma 0 */
   scanf("%d", &n);                /* prima lettura, fuori dal ciclo */
   while (n >= 0)
   {
      somma = somma + n;           /* elabora il dato gia' letto... */
      scanf("%d", &n);             /* ...poi leggi il successivo */
   }
   printf("somma: %d\n", somma);
   return 0;
}
/*@end*/
