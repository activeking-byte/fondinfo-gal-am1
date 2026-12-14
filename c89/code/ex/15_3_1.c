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

/*@snip main*/
void CancellaTutti(Lista *pL, int v)
{
   int i, k;

   k = 0;                            /* prima cella libera della parte tenuta */
   for (i = 0; i < pL->N; i++)
      if (pL->Seq[i] != v)
      {
         pL->Seq[k] = pL->Seq[i];
         k++;
      }
   pL->N = k;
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
   CancellaTutti(&L, x);
   Stampa(L);
   return 0;
}
