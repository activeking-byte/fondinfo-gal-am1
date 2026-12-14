/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM], P[DIM], D[DIM];
   int n, i, np, nd;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   np = 0;                          /* prima posizione libera di P */
   nd = 0;                          /* prima posizione libera di D */
   for (i = 0; i < n; i++)
      if (V[i] % 2 == 0)
      {
         P[np] = V[i];
         np++;
      }
      else
      {
         D[nd] = V[i];
         nd++;
      }
   printf("pari:");
   for (i = 0; i < np; i++)
      printf(" %d", P[i]);
   printf("\ndispari:");
   for (i = 0; i < nd; i++)
      printf(" %d", D[i]);
   printf("\n");
   return 0;
}
/*@end*/
