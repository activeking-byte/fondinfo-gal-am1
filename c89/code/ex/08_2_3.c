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
   i = 0;
   while (i < n / 2 && V[i] == V[n - 1 - i])   /* basta meta' array */
      i++;
   if (i == n / 2)
      printf("simmetrico\n");
   else
      printf("non simmetrico\n");
   return 0;
}
/*@end*/
