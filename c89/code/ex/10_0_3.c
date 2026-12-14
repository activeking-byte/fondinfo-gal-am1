/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100
int main()
{
   char S[DIM];

   scanf("%99s", S);
   printf("%d\n", (int) strlen(S));
   return 0;
}
/*@end*/
