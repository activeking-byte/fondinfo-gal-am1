/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

/* Fusione senza ripetizioni di A (n elementi) e B (m elementi), entrambi
   strettamente crescenti. Scrive in C solo se C != NULL; restituisce
   comunque il numero di elementi del risultato. */
int Fusione(int A[], int n, int B[], int m, int C[])
{
   int i, j, k, x;
   i = 0;
   j = 0;
   k = 0;
   while (i < n || j < m)
   {
      if (j == m || (i < n && A[i] < B[j]))
      {
         x = A[i];
         i++;
      }
      else if (i == n || B[j] < A[i])
      {
         x = B[j];
         j++;
      }
      else                         /* A[i] == B[j]: si prende una volta sola */
      {
         x = A[i];
         i++;
         j++;
      }
      if (C != NULL)
         C[k] = x;
      k++;
   }
   return k;
}

/* Legge una lunghezza (>= 1) e altrettanti interi in un array dinamico */
int *LeggiArray(int *pn)
{
   int *V, i;
   scanf("%d", pn);
   V = malloc(*pn * sizeof(int));
   if (V != NULL)
      for (i = 0; i < *pn; i++)
         scanf("%d", &V[i]);
   return V;
}

int main(void)
{
   int *A, *B, *C, n, m, k, i;
   A = LeggiArray(&n);
   B = LeggiArray(&m);
   if (A == NULL || B == NULL)
   {
      free(A);
      free(B);
      return 0;
   }
   k = Fusione(A, n, B, m, NULL);    /* prima passata: solo la misura */
   C = malloc(k * sizeof(int));
   if (C != NULL)
   {
      Fusione(A, n, B, m, C);        /* seconda passata: si riempie C */
      printf("%d", C[0]);
      for (i = 1; i < k; i++)
         printf(" %d", C[i]);
      printf("\n");
   }
   free(A);
   free(B);
   free(C);
   return 0;
}
/*@end*/
