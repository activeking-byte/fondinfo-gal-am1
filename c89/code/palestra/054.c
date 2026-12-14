/*@snip main*/
#include <stdio.h>

int Distanza(char A[], char B[])
{
   int i, k;

   i = 0;
   k = 0;
   while (A[i] != '\0' && B[i] != '\0')
   {
      if (A[i] != B[i])
         k++;
      i++;
   }
   if (A[i] != B[i])             /* una e' finita e l'altra no */
      return -1;
   return k;
}

int main()
{
   char A[100], B[100];

   scanf("%99s %99s", A, B);
   printf("%d\n", Distanza(A, B));
   return 0;
}
/*@end*/
