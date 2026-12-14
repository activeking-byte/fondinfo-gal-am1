#include <stdio.h>
#define MAXEL 100

typedef struct {
   int N;            /* numero di elementi significativi */
   int Seq[MAXEL];   /* significativi solo Seq[0] .. Seq[N-1] */
} Lista;

void InserisciInCoda(Lista *pL, int v)
{
   if (pL->N < MAXEL)               /* c'e' posto? */
   {
      pL->Seq[pL->N] = v;           /* Seq[N] e' la prima cella libera */
      pL->N++;
   }
}

/*@snip main*/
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
   printf("%d\n", Ricerca(L, x));
   return 0;
}
