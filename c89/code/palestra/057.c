/*@snip main*/
#include <stdio.h>
#include <string.h>

/* A e B contengono le cifre dalla meno significativa; R riceve la somma, scritta allo stesso modo */
int Somma(int A[], int na, int B[], int nb, int R[])
{
   int i, n, riporto, s;

   if (na > nb)
      n = na;
   else
      n = nb;
   riporto = 0;
   for (i = 0; i < n; i++)
   {
      s = riporto;
      if (i < na)
         s = s + A[i];
      if (i < nb)
         s = s + B[i];
      R[i] = s % 10;
      riporto = s / 10;
   }
   if (riporto > 0)
   {
      R[n] = riporto;
      n++;
   }
   return n;
}

int main()
{
   char X[51], Y[51];
   int A[50], B[50], R[51];
   int na, nb, nr, i;

   scanf("%50s %50s", X, Y);
   na = (int) strlen(X);
   nb = (int) strlen(Y);
   for (i = 0; i < na; i++)
      A[i] = X[na - 1 - i] - '0';
   for (i = 0; i < nb; i++)
      B[i] = Y[nb - 1 - i] - '0';
   nr = Somma(A, na, B, nb, R);
   for (i = nr - 1; i >= 0; i--)
      printf("%d", R[i]);
   printf("\n");
   return 0;
}
/*@end*/
