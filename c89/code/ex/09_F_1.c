/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int A[DIM], B[DIM];
   int n, m, i, j, imin, t, iA, iB, k, ult;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   scanf("%d", &m);
   for (i = 0; i < m; i++)
      scanf("%d", &B[i]);

   /* passo 1: ordinamento per selezione (2.1) di A e di B */
   for (i = 0; i < n - 1; i++)
   {
      imin = i;
      for (j = i + 1; j < n; j++)
         if (A[j] < A[imin])
            imin = j;
      t = A[i];
      A[i] = A[imin];
      A[imin] = t;
   }
   for (i = 0; i < m - 1; i++)
   {
      imin = i;
      for (j = i + 1; j < m; j++)
         if (B[j] < B[imin])
            imin = j;
      t = B[i];
      B[i] = B[imin];
      B[imin] = t;
   }

   /* passo 2: scansione congiunta come nella fusione (3.2) */
   iA = 0;
   iB = 0;
   k = 0;                           /* valori stampati */
   ult = 0;                         /* ultimo valore stampato */
   while (iA < n && iB < m)         /* finito uno, non ci sono altri comuni */
   {
      if (A[iA] < B[iB])
         iA++;
      else if (A[iA] > B[iB])
         iB++;
      else
      {
         /* passo 3: come in 2.4, si scarta la copia dell'ultimo tenuto */
         if (k == 0 || A[iA] != ult)
         {
            if (k > 0)
               printf(" ");
            printf("%d", A[iA]);
            ult = A[iA];
            k++;
         }
         iA++;
         iB++;
      }
   }
   if (k == 0)
      printf("nessuno");
   printf("\n");
   return 0;
}
/*@end*/
