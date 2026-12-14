/*@snip main*/
#include <stdio.h>

int Primo(int n)
{
   int d;

   if (n < 2)
      return 0;
   for (d = 2; d * d <= n; d++)
      if (n % d == 0)
         return 0;
   return 1;
}

int main()
{
   int n, p;

   scanf("%d", &n);
   p = 2;
   while (!(Primo(p) && Primo(n - p)))   /* termina: n pari > 2 (Goldbach verificata) */
      p++;
   printf("%d = %d + %d\n", n, p, n - p);
   return 0;
}
/*@end*/
