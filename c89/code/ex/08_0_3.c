/*@snip main*/
#include <stdio.h>
#define DIM 5
int main()
{
   int V[DIM];
   int i;

   for (i = 0; i < DIM; i++)
      scanf("%d", &V[i]);
   for (i = 0; i < DIM; i++)
      printf("%d %d\n", i, V[i]);
   return 0;
}
/*@end*/
