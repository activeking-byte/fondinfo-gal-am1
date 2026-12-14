/*@snip main*/
#include <stdio.h>
int main()
{
   int n;
   char c;

   scanf("%d", &n);
   if (n < 10)
      c = '0' + n;
   else
      c = 'A' + (n - 10);
   printf("%c\n", c);
   return 0;
}
/*@end*/
