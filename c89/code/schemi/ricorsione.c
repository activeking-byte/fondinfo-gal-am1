/* Schema: caso base e passo ricorsivo (lezione 16). */
#include <stdio.h>

/*@snip fun*/
int SommaArr(int V[], int n)
{
   if (n == 0)                            /* caso base: nessun elemento */
      return 0;
   return SommaArr(V, n - 1) + V[n - 1];  /* passo: problema piu' piccolo + un elemento */
}
/*@end*/

int main()
{
   int V[5] = {3, 1, 4, 1, 5};
   printf("%d %d\n", SommaArr(V, 5), SommaArr(V, 0));
   return 0;
}
