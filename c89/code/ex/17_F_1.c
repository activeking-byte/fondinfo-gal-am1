#include <stdio.h>

/*@snip main*/
/* Legge interi non negativi fino a un negativo e stampa, in ordine inverso,
   i soli valori maggiori del valore letto subito prima. Restituisce il
   valore letto da questa chiamata (negativo se e' il terminatore). */
int InvertiCond(void)
{
   int n, m;
   scanf("%d", &n);
   if (n >= 0)                     /* n non e' il terminatore */
   {
      m = InvertiCond();           /* m: il dato letto subito dopo n */
      if (m >= 0 && m > n)
         printf("%d\n", m);
   }
   return n;
}
/*@end*/

int main(void)
{
   InvertiCond();
   return 0;
}
