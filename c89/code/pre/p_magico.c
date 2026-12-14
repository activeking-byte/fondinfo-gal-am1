/*@snip main*/
#include <stdio.h>
#define Q 3
int main()
{
   int M[Q][Q] = {{2, 7, 6}, {9, 5, 1}, {4, 3, 8}};
   int i, j, rif, sr, sc, d1, d2, magico;

   rif = 0;
   for (j = 0; j < Q; j++)
      rif = rif + M[0][j];                 /* somma di riferimento */
   d1 = 0;
   d2 = 0;
   magico = 1;
   for (i = 0; i < Q && magico; i++)
   {
      sr = 0;
      sc = 0;
      for (j = 0; j < Q; j++)
      {
         sr = sr + M[i][j];                /* riga i */
         sc = sc + M[j][i];                /* colonna i */
      }
      if (sr != rif || sc != rif)
         magico = 0;
      d1 = d1 + M[i][i];
      d2 = d2 + M[i][Q - 1 - i];
   }
   if (d1 != rif || d2 != rif)
      magico = 0;
   printf("%d\n", magico);
   return 0;
}
/*@end*/
