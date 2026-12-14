/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, somma, sopra;
   double media;

   scanf("%d", &n);
   somma = 0;
   for (i = 0; i < n; i++)
   {
      scanf("%d", &V[i]);
      somma = somma + V[i];
   }
   media = (double)somma / n;
   sopra = 0;
   for (i = 0; i < n; i++)          /* la media si conosce solo dopo aver letto tutto */
      if (V[i] > media)
         sopra++;
   printf("media: %.2f\n", media);
   printf("sopra la media: %d\n", sopra);
   return 0;
}
/*@end*/
