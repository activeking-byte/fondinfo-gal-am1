/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   char S[DIM];
   int n, p, i, trovato;

   scanf("%99s", S);
   n = 0;
   while (S[n] != '\0')
      n++;
   p = 0;
   trovato = 0;
   while (!trovato)
   {
      p++;
      if (n % p == 0)
      {
         trovato = 1;               /* vale se per ogni i >= p si ha S[i] == S[i - p] */
         for (i = p; i < n; i++)
            if (S[i] != S[i - p])
               trovato = 0;
      }
   }
   printf("periodo: %d\n", p);
   printf("ripetizioni: %d\n", n / p);
   return 0;
}
/*@end*/
