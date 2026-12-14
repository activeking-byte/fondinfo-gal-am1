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
Lista Intersezione(Lista A, Lista B)
{
   Lista R;
   int i;

   R.N = 0;
   for (i = 0; i < A.N; i++)
      if (Ricerca(B, A.Seq[i]) != -1 && Ricerca(R, A.Seq[i]) == -1)
         InserisciInCoda(&R, A.Seq[i]);
   return R;
}
/*@end*/

Lista LeggiLista(void)
{
   Lista L;
   int v;

   L.N = 0;
   scanf("%d", &v);
   while (v != 0)
   {
      InserisciInCoda(&L, v);
      scanf("%d", &v);
   }
   return L;
}

int main()
{
   Lista A, B;

   A = LeggiLista();
   B = LeggiLista();
   Stampa(Intersezione(A, B));
   return 0;
}
