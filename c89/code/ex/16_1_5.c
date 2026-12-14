#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Somma dei primi n elementi di V, con n >= 0 */
int SommaArr(int V[], int n)
{
   if (n == 0)
      return 0;                        /* nessun elemento */
   return SommaArr(V, n - 1) + V[n - 1];  /* i primi n-1, poi l'ultimo */
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   printf("%d\n", SommaArr(V, n));
   return 0;
}
