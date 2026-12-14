#include <stdio.h>

/*@snip main*/
/* Legge interi fino a un negativo e li stampa al contrario, uno per riga */
void Inverti(void)
{
   int n;
   scanf("%d", &n);                /* leggi */
   if (n < 0)
      return;                      /* tappo: non si stampa */
   Inverti();                      /* chiama: legge e stampa tutto il resto */
   printf("%d\n", n);              /* stampa: il proprio dato, per ultimo */
}
/*@end*/

int main(void)
{
   Inverti();
   return 0;
}
