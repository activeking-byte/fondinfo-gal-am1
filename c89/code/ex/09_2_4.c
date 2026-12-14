/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, j, x;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   scanf("%d", &x);
   j = 0;                           /* j <= i: si scrive solo su celle gia' lette */
   for (i = 0; i < n; i++)
      if (V[i] != x)
      {
         V[j] = V[i];
         j++;
      }
   n = j;
   printf("restano %d:", n);
   for (i = 0; i < n; i++)
      printf(" %d", V[i]);
   printf("\n");
   return 0;
}
/*@end*/
