#include <stdio.h>

/*@snip dato*/
int Quadrato(int x)
{
   return x * x;
}
/*@end*/

/*@snip main*/
int main()
{
   int a, b;

   scanf("%d %d", &a, &b);
   printf("%d\n", Quadrato(a) + Quadrato(b));
   return 0;
}
/*@end*/
