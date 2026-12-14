/*@snip main*/
#include <stdio.h>
#include <string.h>
int main()
{
   char S[100], T[100];
   int k, ls, lt, i;

   scanf("%99s%99s%d", S, T, &k);
   ls = (int) strlen(S);
   lt = (int) strlen(T);
   for (i = ls; i >= k; i--)
      S[i + lt] = S[i];
   for (i = 0; i < lt; i++)
      S[k + i] = T[i];
   printf("%s\n", S);
   return 0;
}
/*@end*/
