/*@snip main*/
#include <stdio.h>

void Genera(char S[], int pos, int n)
{
   if (pos == n)
   {
      S[n] = '\0';
      printf("%s\n", S);
      return;
   }
   S[pos] = '0';
   Genera(S, pos + 1, n);
   if (pos == 0 || S[pos - 1] != '1')
   {
      S[pos] = '1';
      Genera(S, pos + 1, n);
   }
}

int main()
{
   char S[11];
   int n;

   scanf("%d", &n);
   Genera(S, 0, n);
   return 0;
}
/*@end*/
