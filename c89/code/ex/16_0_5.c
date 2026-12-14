#include <stdio.h>

/*@snip main*/
int Mosse(int n)
{
   if (n == 0)
      return 0;
   return 2 * Mosse(n - 1) + 1;   /* una sola chiamata, usata due volte */
}
/*@end*/

/*@snip dato*/
int main()
{
   int n;

   scanf("%d", &n);
   printf("%d\n", Mosse(n));
   return 0;
}
/*@end*/
