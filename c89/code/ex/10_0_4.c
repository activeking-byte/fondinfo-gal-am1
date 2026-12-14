/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM];
   int k;

   scanf("%99s %d", S, &k);
   printf("%c\n", S[k]);
   return 0;
}
/*@end*/
