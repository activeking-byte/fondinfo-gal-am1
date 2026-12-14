/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM];
   char t;
   int i, j;

   scanf("%99s", S);
   j = 0;
   while (S[j] != '\0')
      j++;
   j--;
   i = 0;
   while (i < j)                    /* solo fino a meta' */
   {
      t = S[i];
      S[i] = S[j];
      S[j] = t;
      i++;
      j--;
   }
   printf("%s\n", S);
   return 0;
}
/*@end*/
