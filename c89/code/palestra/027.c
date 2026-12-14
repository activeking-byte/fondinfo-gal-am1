/*@snip main*/
#include <stdio.h>
#define DIM 101
int main()
{
   int P[DIM], n, i, v;

   scanf("%d", &n);
   for (i = 0; i <= n; i++)
      P[i] = 0;
   for (i = 0; i < n; i++)
   {
      scanf("%d", &v);
      P[v] = 1;
   }
   i = 0;
   while (P[i] == 1)
      i++;
   printf("%d\n", i);
   return 0;
}
/*@end*/
