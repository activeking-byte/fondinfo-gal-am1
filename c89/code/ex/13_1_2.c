/*@snip main*/
#include <stdio.h>

int main()
{
   int a, b;
   int *p, *q;

   scanf("%d %d", &a, &b);
   p = &a;
   q = &b;
   *p = *p + *q;
   p = q;
   *p = *p * 2;
   printf("%d %d\n", a, b);
   return 0;
}
/*@end*/
