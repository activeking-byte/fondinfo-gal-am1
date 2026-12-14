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

/*@snip main*/
void InserisciInOrdine(Lista *pL, int v)
{
   int i;

   if (pL->N >= MAXEL)
      return;
   i = pL->N - 1;
   while (i >= 0 && pL->Seq[i] > v)   /* sposta a destra, dall'ultimo */
   {
      pL->Seq[i + 1] = pL->Seq[i];
      i--;
   }
   pL->Seq[i + 1] = v;                /* vale anche se v e' il minimo */
   pL->N++;
}
/*@end*/

int main()
{
   Lista L;
   int v;

   L.N = 0;
   scanf("%d", &v);
   while (v != 0)
   {
      InserisciInOrdine(&L, v);
      scanf("%d", &v);
   }
   Stampa(L);
   return 0;
}
