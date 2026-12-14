#include <stdio.h>

/*@snip main*/
int chiamate = 0;                /* globale: la vedono la funzione e il main */

/* b elevato a e, con e >= 0, dimezzando l'esponente */
int PotVeloce(int b, int e)
{
   int h;
   chiamate++;
   if (e == 0)
      return 1;
   h = PotVeloce(b, e / 2);      /* una sola chiamata; il risultato si riusa */
   if (e % 2 == 0)
      return h * h;
   return b * h * h;
}
/*@end*/

int main(void)
{
   int b, e, r;
   scanf("%d %d", &b, &e);
   r = PotVeloce(b, e);
   printf("%d %d\n", r, chiamate);
   return 0;
}
