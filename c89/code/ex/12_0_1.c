#include <stdio.h>

/*@snip main*/
int Quadrato(int x)
{
   return x * x;
}
/*@end*/

/*@snip dato*/
int main()
{
   int n;

   scanf("%d", &n);
   printf("%d\n", Quadrato(n));
   return 0;
}
/*@end*/
