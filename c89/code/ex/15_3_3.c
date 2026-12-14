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
Lista CodificaRLC(int A[], int n)
{
   Lista Cod;
   int i, corr;

   Cod.N = 0;
   InserisciInCoda(&Cod, 0);         /* corsa di zeri, per ora lunga 0 */
   corr = 0;
   for (i = 0; i < n; i++)
   {
      if (A[i] != corr)              /* cambia il bit: si apre una nuova corsa */
      {
         corr = A[i];
         InserisciInCoda(&Cod, 0);
      }
      Cod.Seq[Cod.N - 1]++;          /* allunga la corsa aperta */
   }
   return Cod;
}
/*@end*/

int main()
{
   int A[MAXEL];
   int n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &A[i]);
   Stampa(CodificaRLC(A, n));
   return 0;
}
