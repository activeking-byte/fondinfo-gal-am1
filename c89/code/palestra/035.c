/*@snip main*/
#include <stdio.h>
int main()
{
   char A[100], B[100];
   int i, a, b, ok;

   scanf("%99s%99s", A, B);
   ok = 1;
   i = 0;
   while (ok && A[i] != '\0' && B[i] != '\0')
   {
      a = A[i];
      b = B[i];
      if (a >= 'A' && a <= 'Z')
         a = a - 'A' + 'a';
      if (b >= 'A' && b <= 'Z')
         b = b - 'A' + 'a';
      if (a != b)
         ok = 0;
      i++;
   }
   if (ok && A[i] == B[i])
      printf("uguali\n");
   else
      printf("diverse\n");
   return 0;
}
/*@end*/
