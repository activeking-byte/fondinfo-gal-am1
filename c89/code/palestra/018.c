/*@snip main*/
#include <stdio.h>
int main()
{
   int n, i, x, ax, migliore, amigliore;

   scanf("%d", &n);
   scanf("%d", &x);
   migliore = x;
   amigliore = x;
   if (amigliore < 0)
      amigliore = -amigliore;
   for (i = 1; i < n; i++)
   {
      scanf("%d", &x);
      ax = x;
      if (ax < 0)
         ax = -ax;
      if (ax < amigliore)
      {
         migliore = x;
         amigliore = ax;
      }
   }
   printf("%d\n", migliore);
   return 0;
}
/*@end*/
