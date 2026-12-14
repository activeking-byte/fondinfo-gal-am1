#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Stampa gli n elementi da V[0] in poi, uno per riga, dall'ultimo al primo */
void StampaInversa(int V[], int n)
{
   if (n == 0)
      return;
   StampaInversa(V + 1, n - 1);    /* prima il resto, al contrario... */
   printf("%d\n", V[0]);           /* ...poi il primo */
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   StampaInversa(V, n);
   return 0;
}
