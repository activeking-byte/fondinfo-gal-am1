/*@snip main*/
#include <stdio.h>
#define DIM 100

void Scambia(int *a, int *b)
{
   int t;

   t = *a;
   *a = *b;
   *b = t;
}

int main()
{
   int V[DIM];
   int n, i, j, imin, scambi;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   scambi = 0;
   for (i = 0; i < n - 1; i++)
   {
      imin = i;
      for (j = i + 1; j < n; j++)
         if (V[j] < V[imin])
            imin = j;
      if (imin != i)
      {
         Scambia(&V[i], &V[imin]);
         scambi++;
      }
   }
   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
   printf("scambi: %d\n", scambi);
   return 0;
}
/*@end*/
