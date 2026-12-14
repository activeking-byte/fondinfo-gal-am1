#include <stdio.h>
int main()
{
   char S[8] = "radar";
   int i, j;
   j = 0;
   while (S[j] != '\0')
      j++;
   j--;
   i = 0;
   while (i < j && S[i] == S[j])
   {
      i++;
      j--;
   }
   if (i >= j)
      printf("palindroma\n");
   else
      printf("non palindroma\n");
   return 0;
}
