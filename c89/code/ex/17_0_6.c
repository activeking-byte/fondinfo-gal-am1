#include <stdio.h>

/*@snip main*/
int Lunghezza(char S[])
{
   if (S[0] == '\0')
      return 0;
   return 1 + Lunghezza(S + 1);
}
/*@end*/

/*@snip dato*/
int main()
{
   char S[50];

   scanf("%49s", S);
   printf("%d\n", Lunghezza(S));
   return 0;
}
/*@end*/
