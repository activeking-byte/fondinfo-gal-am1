#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Stampa gli elementi in ordine e poi in ordine inverso */
void Specchio(int V[], int n)
{
   if (n == 0)
      return;
   printf("%d\n", V[0]);           /* all'andata */
   Specchio(V + 1, n - 1);
   printf("%d\n", V[0]);           /* al ritorno */
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   Specchio(V, n);
   return 0;
}
