#include <stdio.h>

/*@snip main*/
/* Legge interi fino a un negativo; restituisce la somma dei dati letti da
   questa chiamata in poi e la stampa dopo aver lasciato stampare le successive */
int SommeInverse(void)
{
   int n, s;
   scanf("%d", &n);
   if (n < 0)
      return 0;                    /* nessun dato da qui in poi */
   s = n + SommeInverse();         /* il proprio dato piu' la somma del seguito */
   printf("%d\n", s);
   return s;
}
/*@end*/

int main(void)
{
   SommeInverse();
   return 0;
}
