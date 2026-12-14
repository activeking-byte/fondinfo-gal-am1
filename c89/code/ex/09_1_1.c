/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, k, imin;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   scanf("%d", &k);
   imin = k;
   for (i = k + 1; i < n; i++)
      if (V[i] < V[imin])           /* stretto: a parita' resta il primo */
         imin = i;
   printf("%d\n", imin);
   return 0;
}
/*@end*/
