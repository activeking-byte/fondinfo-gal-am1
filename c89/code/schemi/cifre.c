/* Schema: cifre di un numero (lezione 7). Somma e numero delle cifre. */
#include <stdio.h>

/*@snip main*/
int main()
{
   int n, cifra, quante, somma;
   scanf("%d", &n);
   quante = 0;
   somma = 0;
   do {                      /* do: anche 0 ha una cifra */
      cifra = n % 10;        /* l'ultima cifra */
      somma = somma + cifra;
      quante = quante + 1;
      n = n / 10;            /* toglie l'ultima cifra */
   } while (n > 0);
   printf("cifre %d somma %d\n", quante, somma);
   return 0;
}
/*@end*/
