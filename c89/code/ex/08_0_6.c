/*@snip main*/
#include <stdio.h>
#define DIM 5
int main()
{
   int V[DIM];
   int i, x, c;

   for (i = 0; i < DIM; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   c = 0;
   for (i = 0; i < DIM; i++)
      if (V[i] == x)
         c++;
   printf("%d\n", c);
   return 0;
}
/*@end*/
