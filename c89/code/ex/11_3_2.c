/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j, k, ok, cont;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   cont = 0;
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
      {
         ok = 1;
         for (k = 0; k < c && ok; k++)     /* minimo della riga i? */
            if (M[i][k] < M[i][j])
               ok = 0;
         for (k = 0; k < r && ok; k++)     /* massimo della colonna j? */
            if (M[k][j] > M[i][j])
               ok = 0;
         if (ok)
         {
            printf("sella in (%d,%d): %d\n", i, j, M[i][j]);
            cont++;
         }
      }
   if (cont == 0)
      printf("nessun punto di sella\n");
   return 0;
}
/*@end*/
