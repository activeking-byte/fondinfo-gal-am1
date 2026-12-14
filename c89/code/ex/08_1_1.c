/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   for (i = n - 1; i >= 0; i--)
   {
      if (i < n - 1)               /* spazio prima di ogni numero tranne il primo stampato */
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
