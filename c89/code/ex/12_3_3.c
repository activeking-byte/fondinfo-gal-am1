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
int NumCifre(int n)
{
   int k;

   k = 1;                   /* anche 0 ha una cifra */
   while (n >= 10)
   {
      n = n / 10;           /* n e' una copia: il chiamante non se ne accorge */
      k++;
   }
   return k;
}

int SommaPotenzeCifre(int n, int k)
{
   int s;

   s = 0;
   do
   {
      s = s + Potenza(n % 10, k);
      n = n / 10;
   } while (n > 0);
   return s;
}
/*@end*/

int main()
{
   int n, k;

   scanf("%d", &n);
   k = NumCifre(n);
   printf("%d %d\n", k, SommaPotenzeCifre(n, k));
   return 0;
}
