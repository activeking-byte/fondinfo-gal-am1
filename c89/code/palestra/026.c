/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM], n, i, x, k, ult;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   k = 0;
   ult = -1;
   for (i = 0; i < n; i++)
      if (V[i] == x)
      {
         k++;
         ult = i;
      }
   if (k == 0)
      printf("assente\n");
   else
      printf("compare %d volte, ultima in posizione %d\n", k, ult);
   return 0;
}
/*@end*/
