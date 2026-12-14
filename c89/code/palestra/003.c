/*@snip main*/
#include <stdio.h>
int main()
{
   double x;
   int cent;

   scanf("%lf", &x);
   cent = (int) (x * 100 + 0.5);
   printf("%d %d\n", cent / 100, cent % 100);
   return 0;
}
/*@end*/
