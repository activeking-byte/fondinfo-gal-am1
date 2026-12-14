/*@snip dato*/
#include <stdio.h>

void Mostra(int V[], int n)
{
   if (n > 0)
   {
      printf("V[0]=%d n=%d\n", V[0], n);
      Mostra(V + 1, n - 1);
   }
}

int main()
{
   int A[100], n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   Mostra(A, n);
   printf("fine\n");
   return 0;
}
/*@end*/
