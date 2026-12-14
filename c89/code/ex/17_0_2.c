#include <stdio.h>

/*@snip main*/
int Ultimo(int V[], int n)
{
   if (n == 1)
      return V[0];
   return Ultimo(V + 1, n - 1);
}
/*@end*/

/*@snip dato*/
int main()
{
   int A[100], n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   printf("%d\n", Ultimo(A, n));
   return 0;
}
/*@end*/
