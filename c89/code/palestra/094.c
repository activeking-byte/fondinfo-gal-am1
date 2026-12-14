/*@snip main*/
#include <stdio.h>

#define MAX 10

int Visita(char M[][MAX + 1], int R, int C, int r, int c)
{
   int celle;

   if (r < 0 || r >= R || c < 0 || c >= C || M[r][c] != '#')
      return 0;
   M[r][c] = '.';
   celle = 1;
   celle += Visita(M, R, C, r - 1, c);
   celle += Visita(M, R, C, r + 1, c);
   celle += Visita(M, R, C, r, c - 1);
   celle += Visita(M, R, C, r, c + 1);
   return celle;
}

int main()
{
   char M[MAX][MAX + 1];
   int R, C, r, c, isole, grandezza, massima;

   scanf("%d %d", &R, &C);
   for (r = 0; r < R; r++)
      scanf("%10s", M[r]);
   isole = 0;
   massima = 0;
   for (r = 0; r < R; r++)
      for (c = 0; c < C; c++)
         if (M[r][c] == '#')
         {
            isole++;
            grandezza = Visita(M, R, C, r, c);
            if (grandezza > massima)
               massima = grandezza;
         }
   printf("isole: %d, la più grande: %d\n", isole, massima);
   return 0;
}
/*@end*/
