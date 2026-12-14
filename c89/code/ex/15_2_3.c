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
void Cancella(Lista *pL, int v)
{
   int k, j;

   k = Ricerca(*pL, v);             /* *pL e' la lista stessa */
   if (k == -1)
      return;                       /* v assente: la lista non cambia */
   for (j = k; j < pL->N - 1; j++)  /* chiude il buco, da sinistra a destra */
      pL->Seq[j] = pL->Seq[j + 1];
   pL->N--;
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
   Cancella(&L, x);
   Stampa(L);
   return 0;
}
