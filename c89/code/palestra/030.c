/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM], n, i, x, inf, sup, med;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   inf = 0;
   sup = n;
   while (inf < sup)
   {
      med = (inf + sup) / 2;
      if (V[med] < x)
         inf = med + 1;
      else
         sup = med;
   }
   printf("%d\n", inf);
   return 0;
}
/*@end*/
