/*@snip main*/
#include <stdio.h>

void ScambiaSomma(int *p, int *q)
{
   *p = *p + *q;
   *q = *p - *q;
   *p = *p - *q;
}

int main()
{
   int a, b;

   scanf("%d %d", &a, &b);
   ScambiaSomma(&a, &b);
   printf("%d %d\n", a, b);
   ScambiaSomma(&a, &a);
   printf("%d\n", a);
   return 0;
}
/*@end*/
