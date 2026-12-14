/* Schema: accumulatore (lezione 5). Legge n e poi n interi; somma e prodotto. */
#include <stdio.h>

/*@snip main*/
int main()
{
   int n, i, x, somma, prodotto;
   scanf("%d", &n);
   somma = 0;                /* somma di nessun dato */
   prodotto = 1;             /* prodotto di nessun dato */
   for (i = 0; i < n; i++) {
      scanf("%d", &x);
      somma += x;
      prodotto = prodotto * x;
   }
   printf("somma %d prodotto %d\n", somma, prodotto);
   return 0;
}
/*@end*/
