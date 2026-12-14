/*@snip main*/
#include <stdio.h>
#define NA 6
#define NB 4
int main()
{
   int A[NA] = {2, 4, 5, 8, 11, 15};
   int B[NB] = {1, 6, 8, 10};
   int C[NA + NB];
   int iA, iB, k;      /* primi non usati in A e B; prima posizione libera in C */

   iA = 0;
   iB = 0;
   k = 0;
   while (iA < NA || iB < NB)
   {
      /* si preleva da A se B e' esaurito, oppure se A ha il minore */
      if (iB >= NB || (iA < NA && A[iA] <= B[iB]))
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
   for (k = 0; k < NA + NB; k++)
      printf("%d ", C[k]);
   printf("\n");
   return 0;
}
/*@end*/
