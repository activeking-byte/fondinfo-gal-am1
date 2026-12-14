#include <stdio.h>
#define MAXN 100

/*@snip main*/
int Ultimo(int V[], int n)
{
   return V[n - 1];
}
/*@end*/

/*@snip dato*/
int main()
{
   int A[MAXN];
   int n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   printf("%d\n", Ultimo(A, n));
   return 0;
}
/*@end*/
