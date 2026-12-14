#include <stdio.h>

/*@snip dato*/
int main()
{
   int a, b;
   int *p, *q;

   scanf("%d %d", &a, &b);
   p = &a;
   q = &b;
   *p = *q;
   printf("%d %d\n", a, b);
   return 0;
}
/*@end*/
