/* Capitolo matrici */
#include <stdio.h>
#define N 4
#define R 3
#define C 5

/*@snip simmetrica*/
/* 1 se la matrice quadrata M e' simmetrica (M[i][j] == M[j][i]).
   Si controlla solo il triangolo sotto la diagonale e ci si ferma
   alla prima dissimmetria. */
int Simmetrica(int M[][N])
{
   int i, j, simm;

   simm = 1;
   for (i = 1; i < N && simm; i++)
      for (j = 0; j < i && simm; j++)
         if (M[i][j] != M[j][i])
            simm = 0;
   return simm;
}
/*@end*/

/*@snip occorrenze*/
/* Numero di occorrenze di n in ciascuna riga */
void OccorrenzePerRiga(int M[][C], int n)
{
   int i, j, occ;

   for (i = 0; i < R; i++)
   {
      occ = 0;                    /* il contatore riparte a ogni riga */
      for (j = 0; j < C; j++)
         if (M[i][j] == n)
            occ++;
      printf("riga %d: %d\n", i, occ);
   }
}
/*@end*/

/*@snip comuni*/
/* Tema d'esame: esiste un valore presente in TUTTE le colonne?
   Si prende ogni candidato della colonna 0 e si verifica che compaia
   in ognuna delle altre colonne. Restituisce 1 e scrive il valore in *val. */
int ComuneAlleColonne(int M[][C], int *val)
{
   int i, j, k, presente, inTutte;

   for (i = 0; i < R; i++)              /* candidato M[i][0] */
   {
      inTutte = 1;
      for (j = 1; j < C && inTutte; j++) /* colonna j */
      {
         presente = 0;
         for (k = 0; k < R && !presente; k++)
            if (M[k][j] == M[i][0])
               presente = 1;
         if (!presente)
            inTutte = 0;
      }
      if (inTutte)
      {
         *val = M[i][0];
         return 1;
      }
   }
   return 0;
}
/*@end*/

/*@snip massimiriga*/
/* 3.1 Il massimo di ogni riga sta in una colonna piu' avanzata
   del massimo della riga precedente? (righe a valori distinti) */
int MassimiAvanzano(int M[][C], int nrighe)
{
   int i, j, posmax, posprec;

   posprec = -1;                     /* la riga 0 non ha vincoli */
   for (i = 0; i < nrighe; i++)
   {
      posmax = 0;                    /* massimo della riga i: posizione */
      for (j = 1; j < C; j++)
         if (M[i][j] > M[i][posmax])
            posmax = j;
      if (posmax <= posprec)
         return 0;                   /* condizione violata: inutile proseguire */
      posprec = posmax;
   }
   return 1;
}
/*@end*/

/*@snip areaperimetro*/
/* Area e perimetro di un oggetto in un'immagine binaria (1 = oggetto).
   Perimetro: pixel dell'oggetto con almeno un vicino (4-connesso) a 0.
   Nessun pixel 1 sul bordo, quindi i vicini esistono sempre. */
#define D 6
void AreaPerimetro(int IM[][D])
{
   int i, j, area, perimetro;

   area = 0;
   perimetro = 0;
   for (i = 1; i < D - 1; i++)
      for (j = 1; j < D - 1; j++)
         if (IM[i][j] == 1)
         {
            area++;
            if (IM[i - 1][j] == 0 || IM[i + 1][j] == 0 ||
                IM[i][j - 1] == 0 || IM[i][j + 1] == 0)
               perimetro++;
         }
   printf("area %d perimetro %d\n", area, perimetro);
}
/*@end*/

/*@snip dispari*/
/* Copia gli elementi dispari di A in B "senza buchi", nell'ordine di
   lettura per righe; le posizioni restanti di B vanno a zero.
   Un solo contatore k basta: riga = k / C, colonna = k % C. */
void CopiaDispari(int A[][C], int B[][C])
{
   int i, j, k;

   k = 0;
   for (i = 0; i < R; i++)
      for (j = 0; j < C; j++)
         if (A[i][j] % 2 != 0)
         {
            B[k / C][k % C] = A[i][j];
            k++;
         }
   while (k < R * C)
   {
      B[k / C][k % C] = 0;
      k++;
   }
}
/*@end*/

void StampaM(int M[][C])
{
   int i, j;
   for (i = 0; i < R; i++)
   {
      for (j = 0; j < C; j++)
         printf("%3d", M[i][j]);
      printf("\n");
   }
}

int main(void)
{
   int S[N][N] = {{1, 12, 5, 0}, {12, 3, 7, 8}, {5, 7, 2, 4}, {0, 8, 4, 9}};
   int A[R][C] = {{3, 8, 1, 3, 5}, {2, 3, 3, 9, 1}, {4, 7, 2, 3, 3}};
   int MA[R][C] = {{11, 3, 8, 2, 0}, {12, 15, 22, 3, 1}, {3, 2, 12, 16, 50}};
   int IM[D][D] = {{0,0,0,0,0,0},{0,1,1,1,0,0},{0,1,1,1,1,0},{0,1,1,1,1,0},{0,0,1,1,0,0},{0,0,0,0,0,0}};
   int B[R][C];
   int v;

   printf("%d ", Simmetrica(S));
   S[3][1] = 7;
   printf("%d\n", Simmetrica(S));
   OccorrenzePerRiga(A, 3);
   if (ComuneAlleColonne(A, &v)) printf("comune %d\n", v); else printf("nessuno\n");
   A[2][4] = 0;
   if (ComuneAlleColonne(A, &v)) printf("comune %d\n", v); else printf("nessuno\n");
   printf("avanzano %d\n", MassimiAvanzano(MA, R));
   MA[2][4] = 0;
   MA[2][0] = 30;
   printf("avanzano %d\n", MassimiAvanzano(MA, R));
   AreaPerimetro(IM);
   CopiaDispari(A, B);
   StampaM(B);
   return 0;
}
