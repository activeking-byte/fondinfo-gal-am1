/*@snip main*/
#include <stdio.h>

int NumDivisori(int n)
{
   int d, k;

   k = 0;
   for (d = 1; d <= n; d++)
      if (n % d == 0)
         k++;
   return k;
}

int main()
{
   int N, n, nd, migliore, divmax;

   scanf("%d", &N);
   migliore = 1;
   divmax = NumDivisori(1);
   for (n = 2; n <= N; n++)
   {
      nd = NumDivisori(n);
      if (nd > divmax)
      {
         divmax = nd;
         migliore = n;
      }
   }
   printf("%d: %d\n", migliore, divmax);
   return 0;
}
/*@end*/
