/*@snip main*/
#include <stdio.h>

void SaltaRipetuti(char S[], char prec)
{
   if (S[0] == '\0')
      return;
   if (S[0] != prec)
      printf("%c", S[0]);
   SaltaRipetuti(S + 1, S[0]);
}

int main()
{
   char S[100];

   scanf("%99s", S);
   SaltaRipetuti(S, '\0');
   printf("\n");
   return 0;
}
/*@end*/
