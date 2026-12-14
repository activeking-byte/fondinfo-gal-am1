/*@snip main*/
#include <stdio.h>
#define N 10
int main()
{
   int A[N] = {10, 7, 5, 5, 1, 7, 7, 8, 6, 9};
   int prec, i;

   prec = A[0];                     /* primo elemento: un solo vicino */
   if (A[0] <= A[1])
      A[0] = 0;
   for (i = 1; i < N - 1; i++)      /* elementi intermedi */
   {
      if (A[i] <= prec || A[i] <= A[i + 1])
      {
         prec = A[i];               /* salva il valore ORIGINALE... */
         A[i] = 0;                  /* ...prima di azzerarlo */
      }
      else
         prec = A[i];
   }
   if (A[N - 1] <= prec)            /* ultimo elemento */
      A[N - 1] = 0;
   for (i = 0; i < N; i++)
      printf("%d ", A[i]);
   printf("\n");
   return 0;
}
/*@end*/
