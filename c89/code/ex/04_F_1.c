/*@snip main*/
#include <stdio.h>
int main()
{
   int g, m, a, bis, giorni;

   scanf("%d%d%d", &g, &m, &a);    /* data valida */
   bis = (a % 4 == 0 && a % 100 != 0) || a % 400 == 0;
   switch (m)                      /* passo 1: quanti giorni ha il mese */
   {
      case 2:
         giorni = 28 + bis;
         break;
      case 4:
      case 6:
      case 9:
      case 11:
         giorni = 30;
         break;
      default:
         giorni = 31;              /* la data è valida: restano i mesi da 31 */
   }
   if (g < giorni)                 /* passo 2: si resta nello stesso mese */
      g = g + 1;
   else if (m < 12)                /* ultimo giorno del mese, non di dicembre */
   {
      g = 1;
      m = m + 1;
   }
   else                            /* 31 dicembre */
   {
      g = 1;
      m = 1;
      a = a + 1;
   }
   printf("%d %d %d\n", g, m, a);
   return 0;
}
/*@end*/
