/*@snip main*/
#include <stdio.h>
int main()
{
   int a;

   scanf("%d", &a);
   if ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0)
      printf("bisestile\n");
   else
      printf("non bisestile\n");
   return 0;
}
/*@end*/
