/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, imax;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   imax = 0;
   for (i = 1; i < n; i++)
      if (V[i] > V[imax])           /* stretto: a parita' resta la prima occorrenza */
         imax = i;
   printf("max %d in posizione %d\n", V[imax], imax);
   return 0;
}
/*@end*/
