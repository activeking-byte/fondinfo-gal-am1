/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int A[DIM], B[DIM];
   int n, m, i, j, cont;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   scanf("%d", &m);
   for (j = 0; j < m; j++)
      scanf("%d", &B[j]);
   cont = 0;
   for (j = 0; j < m; j++)
   {
      i = 0;                        /* ogni ricerca riparte dall'inizio di A */
      while (i < n && A[i] != B[j])
         i++;
      if (i < n)
         cont++;
   }
   printf("%d\n", cont);
   return 0;
}
/*@end*/
