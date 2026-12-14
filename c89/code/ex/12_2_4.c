#include <stdio.h>

int Potenza(int base, int n)
{
   int i, p;

   p = 1;
   for (i = 1; i <= n; i++)
      p = p * base;
   return p;
}

/*@snip main*/
int SommaPotenze(int b, int n)
{
   int k, s;

   s = 0;
   for (k = 0; k <= n; k++)
      s = s + Potenza(b, k);
   return s;
}
/*@end*/

int main()
{
   int b, n;

   scanf("%d %d", &b, &n);
   printf("%d\n", SommaPotenze(b, n));
   return 0;
}
