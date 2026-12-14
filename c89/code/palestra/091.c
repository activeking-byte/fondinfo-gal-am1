/*@snip main*/
#include <stdio.h>

int Decodifiche(char S[])
{
   int modi;

   if (S[0] == '\0')
      return 1;
   if (S[0] == '0')
      return 0;
   modi = Decodifiche(S + 1);
   if (S[1] != '\0' && (S[0] == '1' || (S[0] == '2' && S[1] <= '6')))
      modi += Decodifiche(S + 2);
   return modi;
}

int main()
{
   char S[31];

   scanf("%30s", S);
   printf("%d\n", Decodifiche(S));
   return 0;
}
/*@end*/
