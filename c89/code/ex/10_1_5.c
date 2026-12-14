/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100
int main()
{
   char A[DIM], B[DIM];
   int r;

   scanf("%99s%99s", A, B);
   r = strcmp(A, B);                /* conta solo il segno */
   if (r == 0)
      printf("uguali\n");
   else if (r < 0)
      printf("%s %s\n", A, B);
   else
      printf("%s %s\n", B, A);
   return 0;
}
/*@end*/
