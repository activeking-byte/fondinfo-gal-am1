/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int A[DIM], B[DIM];
   int n, i, j, s;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   scanf("%d", &s);
   j = 0;                           /* prima posizione libera di B */
   for (i = 0; i < n; i++)
      if (A[i] > s)
      {
         B[j] = A[i];
         j++;
      }
   printf("copiati %d:", j);        /* j e' anche il numero di copiati */
   for (i = 0; i < j; i++)
      printf(" %d", B[i]);
   printf("\n");
   return 0;
}
/*@end*/
