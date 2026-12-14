#include <stdio.h>
int MinMax(int V[], int n, int *pmin, int *pmax)
{
   int i;
   if (n <= 0)
      return 0;
   *pmin = V[0];
   *pmax = V[0];
   for (i = 1; i < n; i++)
   {
      if (V[i] < *pmin)
         *pmin = V[i];
      if (V[i] > *pmax)
         *pmax = V[i];
   }
   return 1;
}
int main()
{
   int A[4] = {4, -2, 9, 0};
   int mn, mx;
   if (MinMax(A, 4, &mn, &mx))
      printf("%d %d\n", mn, mx);
   return 0;
}
