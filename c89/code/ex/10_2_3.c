/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char A[DIM], B[DIM];
   int k;

   scanf("%99s%99s", A, B);
   k = 0;
   while (A[k] != '\0' && A[k] == B[k])   /* se B finisce, B[k] = '\0' e' diverso */
      k++;
   printf("%d\n", k);
   return 0;
}
/*@end*/
