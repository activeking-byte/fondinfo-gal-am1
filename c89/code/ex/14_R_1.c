/*@snip main*/
#include <stdio.h>
#define DIM 100

void Leggi(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
}

int Unione(int A[], int na, int B[], int nb, int C[])
{
   int i, j, k;

   i = 0;
   j = 0;
   k = 0;
   while (i < na && j < nb)
   {
      if (A[i] < B[j])
      {
         C[k] = A[i];
         i++;
      }
      else if (A[i] > B[j])
      {
         C[k] = B[j];
         j++;
      }
      else                          /* valore comune: si copia una volta sola */
      {
         C[k] = A[i];
         i++;
         j++;
      }
      k++;
   }
   while (i < na)
   {
      C[k] = A[i];
      i++;
      k++;
   }
   while (j < nb)
   {
      C[k] = B[j];
      j++;
      k++;
   }
   return k;
}

int main()
{
   int A[DIM], B[DIM], C[2 * DIM];
   int na, nb, nc, i;

   scanf("%d", &na);
   Leggi(A, na);
   scanf("%d", &nb);
   Leggi(B, nb);
   nc = Unione(A, na, B, nb, C);
   for (i = 0; i < nc; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", C[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
