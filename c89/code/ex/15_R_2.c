/*@snip main*/
#include <stdio.h>

typedef struct {
   int num;
   int den;
} Frazione;

int Mcd(int a, int b)
{
   int r;

   while (b != 0)                /* Euclide: (a, b) -> (b, a % b) */
   {
      r = a % b;
      a = b;
      b = r;
   }
   return a;
}

Frazione Somma(Frazione f, Frazione g)
{
   Frazione s;
   int m;

   s.num = f.num * g.den + g.num * f.den;
   s.den = f.den * g.den;
   m = Mcd(s.num, s.den);        /* den > 0, quindi m >= 1 anche se num e' 0 */
   s.num = s.num / m;
   s.den = s.den / m;
   return s;
}

int main()
{
   Frazione tot, f;
   int n, i;

   tot.num = 0;                  /* 0/1: elemento neutro della somma */
   tot.den = 1;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
   {
      scanf("%d %d", &f.num, &f.den);
      tot = Somma(tot, f);
   }
   printf("%d/%d\n", tot.num, tot.den);
   return 0;
}
/*@end*/
