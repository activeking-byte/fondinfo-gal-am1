/*@snip main*/
#include <stdio.h>

int Minori(int V[], int n, int x)
{
   if (n == 0)
      return 0;
   return (V[0] < x) + Minori(V + 1, n - 1, x);
}

int Inversioni(int V[], int n)
{
   if (n == 0)
      return 0;
   return Minori(V + 1, n - 1, V[0]) + Inversioni(V + 1, n - 1);
}

int main()
{
   int V[100], n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   printf("%d\n", Inversioni(V, n));
   return 0;
}
/*@end*/
