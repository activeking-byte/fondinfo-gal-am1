#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Conta gli elementi uguali alla propria posizione nell'array completo.
   pos = posizione (nell'array completo) dell'elemento V[0]; 0 all'inizio */
int ContaPosUguali(int V[], int n, int pos)
{
   if (n == 0)
      return 0;
   if (V[0] == pos)
      return 1 + ContaPosUguali(V + 1, n - 1, pos + 1);
   return ContaPosUguali(V + 1, n - 1, pos + 1);
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   printf("%d\n", ContaPosUguali(V, n, 0));
   return 0;
}
