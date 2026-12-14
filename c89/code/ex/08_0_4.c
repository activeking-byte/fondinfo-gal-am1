/*@snip main*/
#include <stdio.h>
#define DIM 5
int main()
{
   int V[DIM];
   int i;

   for (i = 0; i < DIM; i++)
      scanf("%d", &V[i]);
   for (i = 0; i < DIM - 1; i++)       /* l'ultima cella non ha un successivo */
      printf("%d\n", V[i] + V[i + 1]);
   return 0;
}
/*@end*/
