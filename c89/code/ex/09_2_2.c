/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, x;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   scanf("%d", &x);
   i = n - 1;
   while (i >= 0 && V[i] > x)       /* sposta a destra i maggiori di x */
   {
      V[i + 1] = V[i];
      i--;
   }
   V[i + 1] = x;                    /* posto liberato */
   n++;

   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
