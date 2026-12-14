#include <stdio.h>

/*@snip main*/
void MinMax(int a, int b, int *pmin, int *pmax)
{
   if (a < b)
   {
      *pmin = a;
      *pmax = b;
   }
   else
   {
      *pmin = b;
      *pmax = a;
   }
}
/*@end*/

/*@snip dato*/
int main()
{
   int a, b, mn, mx;

   scanf("%d %d", &a, &b);
   MinMax(a, b, &mn, &mx);
   printf("%d %d\n", mn, mx);
   return 0;
}
/*@end*/
