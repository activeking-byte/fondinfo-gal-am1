/*@snip main*/
#include <stdio.h>
#define MAXEL 100

typedef struct {
   int N;            /* numero di elementi significativi */
   int Seq[MAXEL];   /* significativi solo Seq[0] .. Seq[N-1], in ordine crescente */
} Lista;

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
   pL->Seq[i + 1] = v;
   pL->N++;
}

int RicercaBinaria(Lista L, int v)
{
   int inf, sup, med;

   inf = 0;
   sup = L.N - 1;                     /* se v c'e', sta in Seq[inf..sup] */
   while (inf <= sup)
   {
      med = (inf + sup) / 2;
      if (L.Seq[med] == v)
         return med;
      if (L.Seq[med] < v)
         inf = med + 1;
      else
         sup = med - 1;
   }
   return -1;
}

int main()
{
   Lista L;
   int v, x, pos;

   L.N = 0;
   scanf("%d", &v);
   while (v != 0)
   {
      InserisciInOrdine(&L, v);
      scanf("%d", &v);
   }
   scanf("%d", &x);
   while (x != 0)
   {
      pos = RicercaBinaria(L, x);
      if (pos >= 0)
         printf("%d: posizione %d\n", x, pos);
      else
         printf("%d: assente\n", x);
      scanf("%d", &x);
   }
   return 0;
}
/*@end*/
