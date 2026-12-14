#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Conta gli elementi positivi preceduti da un negativo.
   precNeg = 1 se l'elemento subito prima di V[0] e' negativo; 0 all'inizio */
int ContaDopoNeg(int V[], int n, int precNeg)
{
   if (n == 0)
      return 0;
   if (V[0] > 0 && precNeg)
      return 1 + ContaDopoNeg(V + 1, n - 1, V[0] < 0);
   return ContaDopoNeg(V + 1, n - 1, V[0] < 0);   /* V[0] diventa il precedente */
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   printf("%d\n", ContaDopoNeg(V, n, 0));
   return 0;
}
