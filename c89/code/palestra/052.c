/*@snip main*/
#include <stdio.h>

int Preleva(int *saldo, int importo)
{
   if (importo > *saldo)
      return 0;
   *saldo = *saldo - importo;
   return 1;
}

int main()
{
   int saldo, richiesta, rifiutati;

   scanf("%d", &saldo);
   rifiutati = 0;
   scanf("%d", &richiesta);
   while (richiesta != 0)
   {
      if (!Preleva(&saldo, richiesta))
         rifiutati++;
      scanf("%d", &richiesta);
   }
   printf("saldo: %d, rifiutati: %d\n", saldo, rifiutati);
   return 0;
}
/*@end*/
