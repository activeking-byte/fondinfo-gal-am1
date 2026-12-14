/*@snip main*/
#include <stdio.h>

int MCD(int a, int b)
{
   int r;

   while (b != 0)           /* algoritmo di Euclide con il resto */
   {
      r = a % b;
      a = b;
      b = r;
   }
   return a;
}

void StampaRidotta(int num, int den)
{
   int m;

   m = MCD(num, den);
   printf("%d/%d\n", num / m, den / m);
}

int main()
{
   int a, b, c, d;

   scanf("%d %d %d %d", &a, &b, &c, &d);
   StampaRidotta(a * d + c * b, b * d);
   return 0;
}
/*@end*/
