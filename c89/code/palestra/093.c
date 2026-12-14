/*@snip main*/
#include <stdio.h>

#define MAX 8

int Vicini(char G[][MAX + 1], int R, int C, int r, int c)
{
   int i, j, conta;

   conta = 0;
   for (i = r - 1; i <= r + 1; i++)
      for (j = c - 1; j <= c + 1; j++)
         if (i >= 0 && i < R && j >= 0 && j < C && (i != r || j != c) && G[i][j] == '#')
            conta++;
   return conta;
}

void Passo(char G[][MAX + 1], char N[][MAX + 1], int R, int C)
{
   int r, c, v;

   for (r = 0; r < R; r++)
   {
      for (c = 0; c < C; c++)
      {
         v = Vicini(G, R, C, r, c);
         if (G[r][c] == '#' && (v == 2 || v == 3))
            N[r][c] = '#';
         else if (G[r][c] == '.' && v == 3)
            N[r][c] = '#';
         else
            N[r][c] = '.';
      }
      N[r][C] = '\0';
   }
}

int main()
{
   char G[MAX][MAX + 1], N[MAX][MAX + 1];
   int R, C, r;

   scanf("%d %d", &R, &C);
   for (r = 0; r < R; r++)
      scanf("%8s", G[r]);
   Passo(G, N, R, C);
   for (r = 0; r < R; r++)
      printf("%s\n", N[r]);
   return 0;
}
/*@end*/
