#include <stdio.h>

/*@snip main*/
int Iniziale(char S[])
{
   if (S[0] >= 'A' && S[0] <= 'Z')
      return 1;
   return 0;
}
/*@end*/

/*@snip dato*/
int main()
{
   char S[50];

   scanf("%49s", S);
   printf("%d\n", Iniziale(S));
   return 0;
}
/*@end*/
