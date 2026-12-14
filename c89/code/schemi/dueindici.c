/* Schema: due indici con ruoli diversi (lezione 9). Copia selettiva dei valori >= s. */
#include <stdio.h>
#define DIM 100

/*@snip main*/
int main()
{
   int A[DIM], B[DIM], n, s, i, j;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   scanf("%d", &s);
   j = 0;                       /* j: prima cella libera di B */
   for (i = 0; i < n; i++)      /* i: elemento di A in esame */
      if (A[i] >= s) {
         B[j] = A[i];
         j++;                   /* j avanza solo quando si scrive */
      }
   for (i = 0; i < j; i++)
      printf("%d ", B[i]);
   printf("\n");
   return 0;
}
/*@end*/
