#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Quante volte x compare tra i primi n elementi di V */
int Conta(int V[], int n, int x)
{
   if (n == 0)
      return 0;
   if (V[n - 1] == x)
      return Conta(V, n - 1, x) + 1;
   return Conta(V, n - 1, x);
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i, x;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   printf("%d\n", Conta(V, n, x));
   return 0;
}
