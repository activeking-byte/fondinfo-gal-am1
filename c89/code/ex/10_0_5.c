/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100
int main()
{
   char A[DIM], B[DIM];

   scanf("%99s %99s", A, B);
   if (strcmp(A, B) == 0)
      printf("uguali\n");
   else
      printf("diverse\n");
   return 0;
}
/*@end*/
