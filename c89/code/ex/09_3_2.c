/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int A[DIM], B[DIM], C[2 * DIM];
   int n, m, iA, iB, k;

   scanf("%d", &n);
   for (iA = 0; iA < n; iA++)
      scanf("%d", &A[iA]);
   scanf("%d", &m);
   for (iB = 0; iB < m; iB++)
      scanf("%d", &B[iB]);
   iA = 0;                          /* primi non usati di A e B */
   iB = 0;
   k = 0;                           /* prima posizione libera di C */
   while (iA < n || iB < m)
   {
      /* si prende da A se B e' finito, oppure se A ha il minore */
      if (iB >= m || (iA < n && A[iA] <= B[iB]))
      {
         C[k] = A[iA];
         iA++;
      }
      else
      {
         C[k] = B[iB];
         iB++;
      }
      k++;
   }
   for (k = 0; k < n + m; k++)
   {
      if (k > 0)
         printf(" ");
      printf("%d", C[k]);
   }
   printf("\n");
   return 0;
}
/*@end*/
