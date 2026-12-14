/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int n, i, j, rif, d2, sr, sc, magico;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      for (j = 0; j < n; j++)
         scanf("%d", &M[i][j]);

   rif = 0;                         /* diagonale e antidiagonale (1.4) */
   d2 = 0;
   for (i = 0; i < n; i++)
   {
      rif = rif + M[i][i];
      d2 = d2 + M[i][n - 1 - i];
   }
   magico = (d2 == rif);
   for (i = 0; i < n && magico; i++)
   {
      sr = 0;
      sc = 0;
      for (j = 0; j < n; j++)
      {
         sr = sr + M[i][j];         /* riga i (1.2) */
         sc = sc + M[j][i];         /* colonna i (1.3) */
      }
      if (sr != rif || sc != rif)
         magico = 0;
   }
   if (magico)
      printf("magico\n");
   else
      printf("non magico\n");
   return 0;
}
/*@end*/
