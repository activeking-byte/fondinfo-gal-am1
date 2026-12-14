#include <stdio.h>

/*@snip main*/
void StampaConPos(int V[], int n, int pos)
{
   if (n > 0)
   {
      printf("%d: %d\n", pos, V[0]);
      StampaConPos(V + 1, n - 1, pos + 1);
   }
}
/*@end*/

/*@snip dato*/
int main()
{
   int A[100], n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   StampaConPos(A, n, 0);
   return 0;
}
/*@end*/
