/*@snip main*/
#include <stdio.h>
int main()
{
   int voto, promossi, rimandati, bocciati, somma;

   promossi = 0;
   rimandati = 0;
   bocciati = 0;
   somma = 0;
   scanf("%d", &voto);
   while (voto != -1)
   {
      if (voto >= 18)
      {
         promossi++;
         somma = somma + voto;      /* la media riguarda solo i promossi */
      }
      else if (voto >= 15)
         rimandati++;
      else
         bocciati++;
      scanf("%d", &voto);
   }
   printf("promossi: %d\n", promossi);
   printf("rimandati: %d\n", rimandati);
   printf("bocciati: %d\n", bocciati);
   if (promossi > 0)
      printf("media promossi: %.2f\n", (double)somma / promossi);
   else
      printf("media promossi: nessuna\n");
   return 0;
}
/*@end*/
