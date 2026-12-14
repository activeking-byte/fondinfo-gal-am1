/*@snip main*/
#include <stdio.h>

int Binomiale(int n, int k)
{
   if (k == 0 || k == n)
      return 1;
   return Binomiale(n - 1, k - 1) + Binomiale(n - 1, k);
}

int main()
{
   int n, k;

   scanf("%d %d", &n, &k);
   printf("%d\n", Binomiale(n, k));
   return 0;
}
/*@end*/
