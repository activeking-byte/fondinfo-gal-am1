/*@snip main*/
#include <stdio.h>
int main()
{
   int n, k, lung, c;

   scanf("%d", &n);
   lung = 1;
   c = 0;
   for (k = 1; k <= n; k++)
   {
      if (c > 0)
         printf(" ");
      printf("%d", k);
      c++;
      if (c == lung)
      {
         printf("\n");
         lung++;
         c = 0;
      }
   }
   if (c > 0)
      printf("\n");
   return 0;
}
/*@end*/
