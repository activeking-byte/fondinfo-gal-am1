#include <stdio.h>
int main()
{
   int v[5] = {10, 20, 30, 40, 50};
   int *p, *q;
   p = v;
   q = p + 3;
   *q = *p + 1;
   p++;
   printf("%d %d %d\n", *p, q[1], (int)(q - p));
   return 0;
}
