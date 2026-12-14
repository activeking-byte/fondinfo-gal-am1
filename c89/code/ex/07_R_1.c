/*@snip main*/
#include <stdio.h>
int main()
{
   int n, pari, dispari;

   scanf("%d", &n);
   pari = 0;
   dispari = 0;
   while (n > 0)
   {
      if (n % 10 % 2 == 0)          /* l'ultima cifra, poi la sua parita' */
         pari++;
      else
         dispari++;
      n = n / 10;
   }
   printf("pari: %d, dispari: %d\n", pari, dispari);
   return 0;
}
/*@end*/
