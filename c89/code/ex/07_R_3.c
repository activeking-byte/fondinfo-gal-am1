/*@snip main*/
#include <stdio.h>
int main()
{
   int c, n, somma;

   n = 0;
   somma = 0;
   scanf("%d", &c);
   while (c != -1)
   {
      n = n * 10 + c;               /* la cifra si aggiunge a destra */
      somma = somma + c;
      scanf("%d", &c);
   }
   printf("numero: %d\n", n);
   printf("somma cifre: %d\n", somma);
   if (n % 9 == 0)
      printf("multiplo di 9\n");
   else
      printf("non multiplo di 9\n");
   return 0;
}
/*@end*/
