/*@snip main*/
#include <stdio.h>
#define DIM 50
int main()
{
   int A[DIM], B[DIM], n, i, s;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   for (i = 0; i < n; i++)
      scanf("%d", &B[i]);
   s = 0;
   for (i = 0; i < n; i++)
      s = s + A[i] * B[i];
   printf("%d\n", s);
   return 0;
}
/*@end*/
