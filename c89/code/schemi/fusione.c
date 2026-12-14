/* Schema: fusione di due array ordinati (lezione 9). */
#include <stdio.h>
#define DIM 100

/*@snip main*/
int main()
{
   int A[DIM], B[DIM], C[2 * DIM], n, m, i, j, k;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   scanf("%d", &m);
   for (j = 0; j < m; j++)
      scanf("%d", &B[j]);
   i = 0;
   j = 0;
   k = 0;
   while (i < n && j < m) {        /* finche' entrambi hanno elementi */
      if (A[i] <= B[j]) {
         C[k] = A[i];
         i++;
      } else {
         C[k] = B[j];
         j++;
      }
      k++;
   }
   while (i < n) {                 /* il resto di A */
      C[k] = A[i];
      i++;
      k++;
   }
   while (j < m) {                 /* il resto di B */
      C[k] = B[j];
      j++;
      k++;
   }
   for (k = 0; k < n + m; k++)
      printf("%d ", C[k]);
   printf("\n");
   return 0;
}
/*@end*/
