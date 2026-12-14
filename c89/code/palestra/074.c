/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int *Derivata(int C[], int n, int *pm)
{
   int *D, i;

   *pm = n - 1;
   if (n == 1)
      return NULL;
   D = malloc((n - 1) * sizeof(int));
   if (D == NULL)
   {
      *pm = 0;
      return NULL;
   }
   for (i = 1; i < n; i++)
      D[i - 1] = i * C[i];
   return D;
}

int main()
{
   int *C, *D, n, m, i;

   scanf("%d", &n);
   C = malloc(n * sizeof(int));
   if (C == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   for (i = 0; i < n; i++)
      scanf("%d", &C[i]);
   D = Derivata(C, n, &m);
   if (m == 0)
      printf("0");
   else
   {
      printf("%d", D[0]);
      for (i = 1; i < m; i++)
         printf(" %d", D[i]);
   }
   printf("\n");
   if (D != NULL)
      free(D);
   free(C);
   return 0;
}
/*@end*/
