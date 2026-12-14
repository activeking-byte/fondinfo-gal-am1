/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM], n, i, t;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   for (i = 0; i < n / 2; i++)
   {
      t = V[i];
      V[i] = V[i + n / 2];
      V[i + n / 2] = t;
   }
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
