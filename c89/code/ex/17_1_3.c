#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Stampa gli n elementi da V[0] in poi, uno per riga, nell'ordine */
void StampaDiretta(int V[], int n)
{
   if (n == 0)
      return;
   printf("%d\n", V[0]);           /* prima il primo... */
   StampaDiretta(V + 1, n - 1);    /* ...poi il resto */
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   StampaDiretta(V, n);
   return 0;
}
