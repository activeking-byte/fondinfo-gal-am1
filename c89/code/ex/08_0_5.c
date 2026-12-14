/*@snip main*/
#include <stdio.h>
#define DIM 5
int main()
{
   int V[DIM];
   int i, max;

   for (i = 0; i < DIM; i++)
      scanf("%d", &V[i]);
   max = V[0];                         /* il massimo della sola cella 0 */
   for (i = 1; i < DIM; i++)
      if (V[i] > max)
         max = V[i];
   printf("%d\n", max);
   return 0;
}
/*@end*/
