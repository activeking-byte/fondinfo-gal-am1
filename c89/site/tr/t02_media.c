#include <stdio.h>
int main()
{
   int x, y;
   float m1, m2;
   scanf("%d%d", &x, &y);
   m1 = (x + y) / 2;
   m2 = (x + y) / 2.0;
   printf("%f %f\n", m1, m2);
   return 0;
}
