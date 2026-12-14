/*@snip main*/
#include <stdio.h>
int main()
{
   float x, coeff, valore;
   char scelta;

   valore = 0.0;
   scanf("%f", &x);
   scanf(" %c", &scelta);
   while (scelta == 's')
   {
      scanf("%f", &coeff);
      valore = valore * x + coeff;   /* p_k(x) = p_{k-1}(x) * x + a_k */
      scanf(" %c", &scelta);
   }
   printf("valore: %f\n", valore);
   return 0;
}
/*@end*/
