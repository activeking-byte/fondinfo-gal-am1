/* Schema: parametro in piu' nella ricorsione (lezione 17). */
#include <stdio.h>

/*@snip fun*/
/* quante posizioni i hanno V[i] == i; pos e' l'indice di V[0] nell'array originale */
int ContaPosUguali(int V[], int n, int pos)
{
   if (n == 0)
      return 0;
   if (V[0] == pos)
      return 1 + ContaPosUguali(V + 1, n - 1, pos + 1);
   return ContaPosUguali(V + 1, n - 1, pos + 1);
}
/*@end*/

int main()
{
   int V[6] = {0, 5, 2, 3, 9, 5};
   printf("%d\n", ContaPosUguali(V, 6, 0));
   return 0;
}
