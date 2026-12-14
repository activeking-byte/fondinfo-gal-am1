/*@snip main*/
#include <stdio.h>
#define MAXR 10
#define C 3

int MinRiga(int M[][C], int i)
{
   int j, m;

   m = M[i][0];
   for (j = 1; j < C; j++)
      if (M[i][j] < m)
         m = M[i][j];
   return m;
}

int MaxColonna(int M[][C], int righe, int j)
{
   int i, m;

   m = M[0][j];
   for (i = 1; i < righe; i++)
      if (M[i][j] > m)
         m = M[i][j];
   return m;
}

int main()
{
   int M[MAXR][C];
   int r, i, j, trovati;

   scanf("%d", &r);
   for (i = 0; i < r; i++)
      for (j = 0; j < C; j++)
         scanf("%d", &M[i][j]);
   trovati = 0;
   for (i = 0; i < r; i++)
      for (j = 0; j < C; j++)
         if (M[i][j] == MinRiga(M, i) && M[i][j] == MaxColonna(M, r, j))
         {
            printf("%d %d\n", i, j);
            trovati++;
         }
   if (trovati == 0)
      printf("nessuno\n");
   return 0;
}
/*@end*/
