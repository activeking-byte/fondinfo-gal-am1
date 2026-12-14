#include <stdio.h>
#define MAXR 10
#define C 3

int Somma(int V[], int n)
{
   int i, s;

   s = 0;
   for (i = 0; i < n; i++)
      s = s + V[i];
   return s;
}

void Stampa(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
}

/*@snip main*/
void SommeRighe(int M[][C], int righe, int S[])
{
   int i;

   for (i = 0; i < righe; i++)
      S[i] = Somma(M[i], C);  /* M[i] e' la riga i: un array di C interi */
}
/*@end*/

int main()
{
   int M[MAXR][C];
   int S[MAXR];
   int r, i, j;

   scanf("%d", &r);
   for (i = 0; i < r; i++)
      for (j = 0; j < C; j++)
         scanf("%d", &M[i][j]);
   SommeRighe(M, r, S);
   Stampa(S, r);
   return 0;
}
