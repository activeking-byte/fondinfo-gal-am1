#include <stdio.h>
#define MAXEL 100

/*@snip main*/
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
/*@end*/

int main()
{
   Lista L;
   int v;

   L.N = 0;
   scanf("%d", &v);
   while (v != 0 && L.N < MAXEL)
   {
      L.Seq[L.N] = v;
      L.N++;
      scanf("%d", &v);
   }
   Stampa(L);
   return 0;
}
