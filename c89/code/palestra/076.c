/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int Elem(int T[], int i, int j)
{
   if (j > i)
      return 0;
   return T[i * (i + 1) / 2 + j];
}

int main()
{
   int *T, n, celle, i, j;

   scanf("%d", &n);
   celle = n * (n + 1) / 2;
   T = malloc(celle * sizeof(int));
   if (T == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   for (i = 0; i < celle; i++)
      scanf("%d", &T[i]);
   for (i = 0; i < n; i++)
   {
      printf("%d", Elem(T, i, 0));
      for (j = 1; j < n; j++)
         printf(" %d", Elem(T, i, j));
      printf("\n");
   }
   printf("celle: %d su %d\n", celle, n * n);
   free(T);
   return 0;
}
/*@end*/
