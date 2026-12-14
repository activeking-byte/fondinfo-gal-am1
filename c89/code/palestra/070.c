/*@snip main*/
#include <stdio.h>

int Sottosequenza(char A[], char B[])
{
   if (A[0] == '\0')
      return 1;
   if (B[0] == '\0')
      return 0;
   if (A[0] == B[0])
      return Sottosequenza(A + 1, B + 1);
   return Sottosequenza(A, B + 1);
}

int main()
{
   char A[50], B[50];

   scanf("%49s %49s", A, B);
   if (Sottosequenza(A, B))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
