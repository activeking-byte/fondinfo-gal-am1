/*@snip main*/
#include <stdio.h>
#define DIM 100

void Dividi(int n, int b, int *q, int *r)
{
   *q = n / b;
   *r = n % b;
}

int main()
{
   char S[DIM];
   int C[32];
   int b1, b2, i, k, v, q, r;

   scanf("%d %d", &b1, &b2);
   scanf("%9s", S);
   v = 0;
   for (i = 0; S[i] != '\0'; i++)   /* Horner: il valore del numerale in base b1 */
      v = v * b1 + (S[i] - '0');

   k = 0;
   do
   {
      Dividi(v, b2, &q, &r);
      C[k] = r;                     /* le cifre escono dalla meno significativa */
      k++;
      v = q;
   } while (v > 0);
   for (i = k - 1; i >= 0; i--)
      printf("%d", C[i]);
   printf("\n");
   return 0;
}
/*@end*/
