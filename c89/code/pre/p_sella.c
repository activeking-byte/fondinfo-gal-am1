/*@snip main*/
#include <stdio.h>
#define R 3
#define C 4
int main()
{
   int M[R][C] = {{5, 3, 6, 4}, {9, 8, 10, 8}, {1, 2, 0, 7}};
   int i, j, k, ok, cont;

   cont = 0;
   for (i = 0; i < R; i++)
      for (j = 0; j < C; j++)
      {
         ok = 1;
         for (k = 0; k < C && ok; k++)     /* minimo della riga i? */
            if (M[i][k] < M[i][j])
               ok = 0;
         for (k = 0; k < R && ok; k++)     /* massimo della colonna j? */
            if (M[k][j] > M[i][j])
               ok = 0;
         if (ok)
         {
            printf("sella in (%d,%d) = %d\n", i, j, M[i][j]);
            cont++;
         }
      }
   printf("%d punti di sella\n", cont);
   return 0;
}
/*@end*/
