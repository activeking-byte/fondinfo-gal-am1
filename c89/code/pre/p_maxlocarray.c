/*@snip main*/
#include <stdio.h>
#define N 10
int main()
{
   int A[N] = {7, 4, 6, 6, 5, 3, 8, 4, 9, 2};
   int R[N];
   int i, sx, dx;      /* esiti dei confronti con i vicini */

   for (i = 0; i < N; i++)
   {
      sx = (i == 0) || (A[i] > A[i - 1]);       /* nessun vicino: ok */
      dx = (i == N - 1) || (A[i] > A[i + 1]);
      if (sx && dx)
         R[i] = A[i];
      else
         R[i] = 0;
   }
   for (i = 0; i < N; i++)
      printf("%d ", R[i]);
   printf("\n");
   return 0;
}
/*@end*/
