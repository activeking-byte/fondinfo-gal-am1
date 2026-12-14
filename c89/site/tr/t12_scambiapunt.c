#include <stdio.h>
void Scambia(int *p, int *q)
{
   int t;
   t = *p;
   *p = *q;
   *q = t;
}
int main()
{
   int a, b;
   a = 1;
   b = 2;
   Scambia(&a, &b);
   printf("%d %d\n", a, b);
   return 0;
}
