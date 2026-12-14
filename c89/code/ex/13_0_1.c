/*@snip main*/
#include <stdio.h>
int main()
{
   int x;
   int *p;

   scanf("%d", &x);
   p = &x;
   *p = *p + 1;
   printf("%d\n", x);
   return 0;
}
/*@end*/
