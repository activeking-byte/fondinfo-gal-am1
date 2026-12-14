#include <stdio.h>

/*@snip main*/
int Differenza(int a, int b)
{
   return a - b;
}
/*@end*/

/*@snip dato*/
int main()
{
   int x, y;

   scanf("%d %d", &x, &y);
   printf("%d\n", Differenza(x, y));
   return 0;
}
/*@end*/
