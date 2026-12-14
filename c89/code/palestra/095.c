/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct {
   int riga, colonna, valore;
} Elemento;

int main()
{
   int M[MAX][MAX], x[MAX], y[MAX];
   Elemento *E;
   int R, C, r, c, k, nz;

   scanf("%d %d", &R, &C);
   nz = 0;
   for (r = 0; r < R; r++)
      for (c = 0; c < C; c++)
      {
         scanf("%d", &M[r][c]);
         if (M[r][c] != 0)
            nz++;
      }
   for (c = 0; c < C; c++)
      scanf("%d", &x[c]);
   E = NULL;
   if (nz > 0)
   {
      E = malloc(nz * sizeof(Elemento));
      if (E == NULL)
         return 1;
   }
   k = 0;
   for (r = 0; r < R; r++)
      for (c = 0; c < C; c++)
         if (M[r][c] != 0)
         {
            E[k].riga = r;
            E[k].colonna = c;
            E[k].valore = M[r][c];
            k++;
         }
   for (r = 0; r < R; r++)
      y[r] = 0;
   for (k = 0; k < nz; k++)
      y[E[k].riga] += E[k].valore * x[E[k].colonna];
   printf("non nulli: %d\n", nz);
   for (r = 0; r < R; r++)
   {
      printf("%d", y[r]);
      if (r < R - 1)
         printf(" ");
   }
   printf("\n");
   if (E != NULL)
      free(E);
   return 0;
}
/*@end*/
