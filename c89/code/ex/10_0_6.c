/*@snip main*/
#include <stdio.h>
#include <string.h>
int main()
{
   char S[20], D[20];

   scanf("%19s", S);
   strcpy(D, S);
   D[0] = '*';
   printf("%s %s\n", S, D);
   return 0;
}
/*@end*/
