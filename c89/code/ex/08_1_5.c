/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int A[DIM], B[DIM];
   int n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   for (i = 0; i < n; i++)
      scanf("%d", &B[i]);
   i = 0;
   while (i < n && A[i] == B[i])    /* ci si ferma alla prima differenza */
      i++;
   if (i == n)
      printf("uguali\n");
   else
      printf("diversi in posizione %d\n", i);
   return 0;
}
/*@end*/
