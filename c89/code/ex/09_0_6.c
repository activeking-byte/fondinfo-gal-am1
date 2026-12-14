/*@snip main*/
#include <stdio.h>
int main()
{
   int A[3], B[3];
   int i, iA, iB;

   for (i = 0; i < 3; i++)
      scanf("%d", &A[i]);
   for (i = 0; i < 3; i++)
      scanf("%d", &B[i]);
   iA = 0;
   iB = 0;
   if (A[iA] <= B[iB])
   {
      printf("%d ", A[iA]);
      iA++;
   }
   else
   {
      printf("%d ", B[iB]);
      iB++;
   }
   if (A[iA] <= B[iB])
      printf("%d\n", A[iA]);
   else
      printf("%d\n", B[iB]);
   return 0;
}
/*@end*/
