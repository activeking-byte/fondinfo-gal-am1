#include <stdio.h>
#define DIM 10

/*@snip main*/
/* 1 se la riga i di M e' strettamente crescente (c colonne), 0 altrimenti */
int RigaCrescente(int M[][DIM], int i, int c)
{
   int j;

   for (j = 1; j < c; j++)
      if (M[i][j] <= M[i][j - 1])      /* confronto con il precedente */
         return 0;
   return 1;
}

/* Quante delle righe da i a r-1 sono strettamente crescenti */
int Righe(int M[][DIM], int i, int r, int c)
{
   if (i == r)
      return 0;                        /* nessuna riga rimasta */
   return RigaCrescente(M, i, c) + Righe(M, i + 1, r, c);
}
/*@end*/

int main()
{
   int M[DIM][DIM], r, c, i, j;

   scanf("%d %d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);
   printf("righe crescenti: %d\n", Righe(M, 0, r, c));
   return 0;
}
