/*@snip main*/
#include <stdio.h>
int main()
{
   int n, i, s;

   scanf("%d", &n);
   s = 0;
   for (i = 1; i <= n; i++)
   {
      s = s + i;
      printf("%d %d\n", i, s);
   }
   printf("fine %d %d\n", i, s);
   return 0;
}
/*@end*/
