/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int A[DIM] = {2, 5, 1, 4, 6, 7, 3, 8, 10, 9};
   int B[DIM] = {0};
   int i, j;           /* i scorre A, j e' la prima posizione libera di B */

   j = 0;
   for (i = 0; i < DIM; i++)
      if (A[i] % 2 == 0)
      {
         B[j] = A[i];
         j++;
      }
   for (i = 0; i < j; i++)          /* j e' anche il numero di elementi copiati */
      printf("%d ", B[i]);
   printf("\n");
   return 0;
}
/*@end*/
