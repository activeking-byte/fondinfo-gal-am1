/*@snip main*/
#include <stdio.h>
#define MAXEL 50

typedef struct {
   int inizio;
   int fine;
} Intervallo;

typedef struct {
   int N;
   Intervallo Seq[MAXEL];
} Agenda;

int Libero(Agenda A, Intervallo r)
{
   int i;

   for (i = 0; i < A.N; i++)
      if (r.inizio < A.Seq[i].fine && A.Seq[i].inizio < r.fine)
         return 0;                   /* si sovrappone all'impegno i */
   return 1;
}

void Aggiungi(Agenda *pA, Intervallo r)
{
   pA->Seq[pA->N] = r;
   pA->N++;
}

int main()
{
   Agenda A;
   Intervallo r;
   int n, i;

   A.N = 0;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
   {
      scanf("%d %d", &r.inizio, &r.fine);
      if (Libero(A, r))
      {
         Aggiungi(&A, r);
         printf("si\n");
      }
      else
         printf("no\n");
   }
   printf("accettate: %d\n", A.N);
   return 0;
}
/*@end*/
