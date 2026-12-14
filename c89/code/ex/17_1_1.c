#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Somma di n elementi a partire da V[0]: il primo piu' la somma del resto */
int SommaRic(int V[], int n)
{
   if (n == 0)
      return 0;
   return V[0] + SommaRic(V + 1, n - 1);   /* il resto comincia da V[1] */
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   printf("%d\n", SommaRic(V, n));
   return 0;
}
