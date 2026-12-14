/*@snip main*/
#include <stdio.h>
int main()
{
   int n, i;

   scanf("%d", &n);
   for (i = n; i >= 1; i--)
   {
      printf("%d\n", i);
      if (i % 5 == 0 || i % 6 == 0)
         i--;
   }
   return 0;
}
/*@end*/
