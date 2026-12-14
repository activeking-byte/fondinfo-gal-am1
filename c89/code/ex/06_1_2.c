/*@snip main*/
#include <stdio.h>
int main()
{
   int n, pari;

   pari = 0;
   scanf("%d", &n);
   while (n >= 0)
   {
      if (n % 2 == 0)
         pari++;                   /* il contatore avanza solo se serve */
      scanf("%d", &n);
   }
   printf("pari: %d\n", pari);
   return 0;
}
/*@end*/
