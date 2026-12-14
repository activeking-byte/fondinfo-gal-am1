#include <stdio.h>

/*@snip main*/
int Fatt(int n)
{
   if (n == 0)
      return 1;
   return n * Fatt(n - 1);
}
/*@end*/

/*@snip dato*/
int main()
{
   int n;

   scanf("%d", &n);
   printf("%d\n", Fatt(n));
   return 0;
}
/*@end*/
