/*@snip main*/
#include <stdio.h>
#define GMAX 10
int main()
{
   float A[GMAX + 1], B[GMAX + 1], R[2 * GMAX + 1];   /* P[i]: coefficiente di x^i */
   int gA, gB, gR, i, j;

   scanf("%d", &gA);
   for (i = gA; i >= 0; i--)         /* coefficienti dal grado massimo */
      scanf("%f", &A[i]);
   scanf("%d", &gB);
   for (i = gB; i >= 0; i--)
      scanf("%f", &B[i]);

   /* somma: il polinomio "corto" vale 0 oltre il suo grado */
   gR = (gA > gB) ? gA : gB;
   for (i = 0; i <= gR; i++)
   {
      R[i] = 0.0;
      if (i <= gA) R[i] = R[i] + A[i];
      if (i <= gB) R[i] = R[i] + B[i];
   }
   for (i = gR; i >= 0; i--)
      printf("%.2f ", R[i]);
   printf("\n");

   /* prodotto: ogni coppia (i,j) contribuisce a x^(i+j) */
   gR = gA + gB;
   for (i = 0; i <= gR; i++)
      R[i] = 0.0;
   for (i = 0; i <= gA; i++)
      for (j = 0; j <= gB; j++)
         R[i + j] = R[i + j] + A[i] * B[j];
   for (i = gR; i >= 0; i--)
      printf("%.2f ", R[i]);
   printf("\n");
   return 0;
}
/*@end*/
