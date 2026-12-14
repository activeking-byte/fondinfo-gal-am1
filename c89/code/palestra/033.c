/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM], n, i, j, imin, t, d, min;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   for (i = 0; i < n - 1; i++)
   {
      imin = i;
      for (j = i + 1; j < n; j++)
         if (V[j] < V[imin])
            imin = j;
      t = V[i];
      V[i] = V[imin];
      V[imin] = t;
   }
   min = V[1] - V[0];
   for (i = 2; i < n; i++)
   {
      d = V[i] - V[i - 1];
      if (d < min)
         min = d;
   }
   printf("%d\n", min);
   return 0;
}
/*@end*/
