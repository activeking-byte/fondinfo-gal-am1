/*@snip main*/
#include <stdio.h>
#define MAXF 30

int chiamateIng = 0, chiamateMemo = 0;
int memo[MAXF + 1];              /* memo[i] == -1: fib(i) non ancora calcolato */

int Fib(int n)
{
   chiamateIng++;
   if (n <= 1)
      return n;
   return Fib(n - 1) + Fib(n - 2);
}

int FibMemo(int n)
{
   chiamateMemo++;
   if (memo[n] == -1)            /* si calcola solo la prima volta */
   {
      if (n <= 1)
         memo[n] = n;
      else
         memo[n] = FibMemo(n - 1) + FibMemo(n - 2);
   }
   return memo[n];
}

int main(void)
{
   int n, i, f;
   scanf("%d", &n);
   for (i = 0; i <= n; i++)
      memo[i] = -1;
   f = Fib(n);
   FibMemo(n);
   printf("%d %d %d\n", f, chiamateIng, chiamateMemo);
   return 0;
}
/*@end*/
