/*@snip main*/
#include <stdio.h>

void Limita(int *p, int lo, int hi)
{
   if (*p < lo)
      *p = lo;
   else if (*p > hi)
      *p = hi;
}

int main()
{
   int lo, hi, n, i, x, prima, modificati;

   scanf("%d %d", &lo, &hi);
   scanf("%d", &n);
   modificati = 0;
   for (i = 0; i < n; i++)
   {
      scanf("%d", &x);
      prima = x;
      Limita(&x, lo, hi);
      if (x != prima)
         modificati++;
      if (i > 0)
         printf(" ");
      printf("%d", x);
   }
   printf("\nmodificati: %d\n", modificati);
   return 0;
}
/*@end*/
