/*@snip main*/
#include <stdio.h>
#include <string.h>
int main()
{
   char S[100];

   scanf("%99s", S);
   printf("%c%c\n", S[0], S[strlen(S) - 1]);
   return 0;
}
/*@end*/
