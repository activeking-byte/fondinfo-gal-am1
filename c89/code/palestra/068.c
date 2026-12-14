/*@snip main*/
#include <stdio.h>

int Alterna(int V[], int n)
{
   if (n == 0)
      return 0;
   return V[0] - Alterna(V + 1, n - 1);
}

int main()
{
   int V[100], n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   printf("%d\n", Alterna(V, n));
   return 0;
}
/*@end*/
