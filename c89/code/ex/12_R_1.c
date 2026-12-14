/*@snip main*/
#include <stdio.h>

int Inverso(int n)
{
   int r;

   r = 0;
   while (n > 0)
   {
      r = r * 10 + n % 10;          /* schema delle cifre: l'ultima di n diventa l'ultima di r */
      n = n / 10;
   }
   return r;
}

int Palindromo(int n)
{
   if (Inverso(n) == n)
      return 1;
   return 0;
}

int main()
{
   int a, b, n, k, s;

   scanf("%d %d", &a, &b);
   k = 0;
   s = 0;
   for (n = a; n <= b; n++)
      if (Palindromo(n))
      {
         k++;
         s = s + n;
      }
   printf("quanti: %d\n", k);
   printf("somma: %d\n", s);
   return 0;
}
/*@end*/
