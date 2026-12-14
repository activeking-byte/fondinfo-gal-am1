/*@snip main*/
#include <stdio.h>

int Primo(int n)
{
   int i;

   if (n < 2)
      return 0;
   for (i = 2; i * i <= n; i++)
      if (n % i == 0)
         return 0;
   return 1;
}

int main()
{
   int n, k, m;

   k = 0;
   m = 0;
   scanf("%d", &n);
   while (n != 0)
   {
      if (Primo(n))
      {
         k++;
         if (n > m)
            m = n;
      }
      scanf("%d", &n);
   }
   if (k == 0)
      printf("nessun primo\n");
   else
   {
      printf("primi: %d\n", k);
      printf("massimo: %d\n", m);
   }
   return 0;
}
/*@end*/
