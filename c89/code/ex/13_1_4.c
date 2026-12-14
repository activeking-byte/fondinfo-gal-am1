#include <stdio.h>

/*@snip main*/
void Scambia(int *p, int *q)
{
   int aux;

   aux = *p;
   *p = *q;
   *q = aux;
}
/*@end*/

int main()
{
   int a, b;

   scanf("%d %d", &a, &b);
   Scambia(&a, &b);
   printf("%d %d\n", a, b);
   return 0;
}
