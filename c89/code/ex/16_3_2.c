#include <stdio.h>

/*@snip main*/
/* Stampa le mosse per spostare n dischi da "da" ad "a" usando "via"
   e restituisce quante sono */
int Hanoi(int n, char da, char a, char via)
{
   int m1, m2;
   if (n == 0)
      return 0;                        /* nessun disco: nessuna mossa */
   m1 = Hanoi(n - 1, da, via, a);      /* libera il disco piu' grande */
   printf("%c->%c\n", da, a);          /* sposta il disco piu' grande */
   m2 = Hanoi(n - 1, via, a, da);      /* rimetti sopra gli altri */
   return m1 + 1 + m2;
}
/*@end*/

int main(void)
{
   int n, m;
   scanf("%d", &n);
   m = Hanoi(n, 'A', 'C', 'B');
   printf("mosse: %d\n", m);
   return 0;
}
