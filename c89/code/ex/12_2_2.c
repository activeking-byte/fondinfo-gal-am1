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
   int n, k, stampati;

   scanf("%d", &n);
   stampati = 0;
   for (k = 2; k <= n; k++)
      if (Primo(k))
      {
         if (stampati > 0)
            printf(" ");      /* lo spazio va prima di ogni numero tranne il primo */
         printf("%d", k);
         stampati++;
      }
   printf("\n");
   return 0;
}
/*@end*/
