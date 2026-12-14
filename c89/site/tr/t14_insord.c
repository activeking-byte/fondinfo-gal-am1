#include <stdio.h>
#define MAXEL 6
typedef struct {
   int N;
   int Seq[MAXEL];
} Lista;
void InserisciInOrdine(Lista *pL, int val)
{
   int i;
   i = pL->N - 1;
   while (i >= 0 && pL->Seq[i] > val)
   {
      pL->Seq[i + 1] = pL->Seq[i];
      i--;
   }
   pL->Seq[i + 1] = val;
   pL->N++;
}
int main()
{
   Lista L = {4, {2, 5, 8, 9}};
   InserisciInOrdine(&L, 6);
   printf("N=%d\n", L.N);
   return 0;
}
