/*@snip main*/
#include <stdio.h>
#define MAXEL 100

typedef struct {
   int N;
   int Seq[MAXEL];
} Lista;

void InserisciInCoda(Lista *pL, int v)
{
   if (pL->N < MAXEL)
   {
      pL->Seq[pL->N] = v;
      pL->N++;
   }
}

void Stampa(Lista L)
{
   int i;

   for (i = 0; i < L.N; i++)
      printf("%d ", L.Seq[i]);
   printf("(N=%d)\n", L.N);
}

void SenzaDoppioni(Lista *pL)
{
   int i, j, k, nuovo;

   k = 0;                            /* Seq[0] .. Seq[k-1]: valori distinti gia' tenuti */
   for (i = 0; i < pL->N; i++)
   {
      nuovo = 1;
      for (j = 0; j < k && nuovo; j++)
         if (pL->Seq[j] == pL->Seq[i])
            nuovo = 0;
      if (nuovo)
      {
         pL->Seq[k] = pL->Seq[i];
         k++;
      }
   }
   pL->N = k;
}

int main()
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
   SenzaDoppioni(&L);
   Stampa(L);
   return 0;
}
/*@end*/
