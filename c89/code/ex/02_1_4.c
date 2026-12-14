/*@snip main*/
#include <stdio.h>
#define SEC_MIN 60
#define MIN_ORA 60
int main()
{
   int ore, minuti;

   scanf("%d%d", &ore, &minuti);
   printf("%d\n", ore * MIN_ORA * SEC_MIN + minuti * SEC_MIN);
   return 0;
}
/*@end*/
