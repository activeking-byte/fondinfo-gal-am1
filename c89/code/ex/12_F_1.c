/*@snip main*/
#include <stdio.h>

int Potenza(int base, int n)                  /* esercizio 1.3 */
{
   int i, p;

   p = 1;
   for (i = 1; i <= n; i++)
      p = p * base;
   return p;
}

int NumCifre(int n)                           /* esercizio 3.3 */
{
   int k;

   k = 1;
   while (n >= 10)
   {
      n = n / 10;
      k++;
   }
   return k;
}

int SommaPotenzeCifre(int n, int k)           /* esercizio 3.3 */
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

int Armstrong(int n)                          /* 1 se n e' di Armstrong */
{
   return SommaPotenzeCifre(n, NumCifre(n)) == n;
}

int main()
{
   int a, b, k, stampati;

   scanf("%d %d", &a, &b);
   stampati = 0;
   for (k = a; k <= b; k++)                   /* schema dell'esercizio 2.2 */
      if (Armstrong(k))
      {
         if (stampati > 0)
            printf(" ");
         printf("%d", k);
         stampati++;
      }
   if (stampati == 0)
      printf("nessuno");
   printf("\n");
   return 0;
}
/*@end*/
