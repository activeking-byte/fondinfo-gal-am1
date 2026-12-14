#include <stdio.h>
#define MAXEL 100

typedef struct {
   int N;            /* numero di elementi significativi */
   int Seq[MAXEL];   /* significativi solo Seq[0] .. Seq[N-1] */
} Lista;

void Stampa(Lista L)
{
   int i;

   for (i = 0; i < L.N; i++)        /* il limite e' L.N, non MAXEL */
      printf("%d ", L.Seq[i]);
   printf("(N=%d)\n", L.N);
}

void InserisciInCoda(Lista *pL, int v)
{
   if (pL->N < MAXEL)               /* c'e' posto? */
   {
      pL->Seq[pL->N] = v;           /* Seq[N] e' la prima cella libera */
      pL->N++;
   }
}

int Ricerca(Lista L, int v)
{
   int i;

   i = 0;
   while (i < L.N && L.Seq[i] != v)
      i++;
   if (i < L.N)
      return i;
   return -1;
}

/*@snip main*/
Lista FunzCancella(Lista L, int v)
{
   int k, j;

   k = Ricerca(L, v);
   if (k != -1)
   {
      for (j = k; j < L.N - 1; j++)
         L.Seq[j] = L.Seq[j + 1];
      L.N--;
   }
   return L;                /* L e' una copia: va restituita */
}
/*@end*/

int main()
{
   Lista L;
   int v, x;

   L.N = 0;
   scanf("%d", &v);
   while (v != 0)
   {
      InserisciInCoda(&L, v);
      scanf("%d", &v);
   }
   scanf("%d", &x);
   L = FunzCancella(L, x);
   Stampa(L);
   return 0;
}
