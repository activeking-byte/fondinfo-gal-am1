/*@snip main*/
#include <stdio.h>

int Completo(int V[])
{
   int visto[5], i;

   for (i = 1; i <= 4; i++)
      visto[i] = 0;
   for (i = 0; i < 4; i++)
      visto[V[i]]++;
   for (i = 1; i <= 4; i++)
      if (visto[i] != 1)
         return 0;
   return 1;
}

int RigaOk(int S[][4], int r)
{
   int V[4], c;

   for (c = 0; c < 4; c++)
      V[c] = S[r][c];
   return Completo(V);
}

int ColonnaOk(int S[][4], int c)
{
   int V[4], r;

   for (r = 0; r < 4; r++)
      V[r] = S[r][c];
   return Completo(V);
}

/* i blocchi 2x2 sono numerati 0..3 per righe: 0 e 1 in alto, 2 e 3 in basso */
int BloccoOk(int S[][4], int b)
{
   int V[4], i, j;

   for (i = 0; i < 2; i++)
      for (j = 0; j < 2; j++)
         V[2 * i + j] = S[2 * (b / 2) + i][2 * (b % 2) + j];
   return Completo(V);
}

int main()
{
   int S[4][4];
   int r, c, b;

   for (r = 0; r < 4; r++)
      for (c = 0; c < 4; c++)
         scanf("%d", &S[r][c]);
   for (r = 0; r < 4; r++)
      if (!RigaOk(S, r))
      {
         printf("errore nella riga %d\n", r + 1);
         return 0;
      }
   for (c = 0; c < 4; c++)
      if (!ColonnaOk(S, c))
      {
         printf("errore nella colonna %d\n", c + 1);
         return 0;
      }
   for (b = 0; b < 4; b++)
      if (!BloccoOk(S, b))
      {
         printf("errore nel blocco %d\n", b + 1);
         return 0;
      }
   printf("corretto\n");
   return 0;
}
/*@end*/
