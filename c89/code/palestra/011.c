/*@snip main*/
#include <stdio.h>
int main()
{
   int n, c, d, u;

   scanf("%d", &n);
   c = n / 100;
   d = n / 10 % 10;
   u = n % 10;
   if (c == d && d == u)
      printf("tutte uguali\n");
   else if (c != d && c != u && d != u)
      printf("tutte diverse\n");
   else
      printf("due uguali\n");
   return 0;
}
/*@end*/
