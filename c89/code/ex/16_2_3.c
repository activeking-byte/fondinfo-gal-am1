#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Massimo dei primi n elementi di V, con n >= 1 */
int MaxArr(int V[], int n)
{
   int m;
   if (n == 1)
      return V[0];               /* un solo elemento: e' il massimo */
   m = MaxArr(V, n - 1);         /* massimo dei primi n-1, salvato una volta */
   if (V[n - 1] > m)
      return V[n - 1];
   return m;
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   printf("%d\n", MaxArr(V, n));
   return 0;
}
