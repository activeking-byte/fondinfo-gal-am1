#include <stdio.h>
#define MAXEL 1000

/*@snip main*/
#define G 4
typedef struct {
   int N;
   int Seq[MAXEL];
} TipoElenco;

TipoElenco Comprimi(TipoElenco Orig)
{
   TipoElenco Comp;
   int e, b, h, uguali, trovato;

   Comp.N = 0;
   e = 0;                                 /* elemento E in esame */
   while (e < Orig.N)
   {
      trovato = 0;
      b = 0;                              /* candidato gruppo base */
      while (!trovato && e + G <= Orig.N && b + G <= Comp.N)
      {
         uguali = 1;                      /* Comp[b..b+3] == Orig[e..e+3] ? */
         for (h = 0; h < G && uguali; h++)
            if (Comp.Seq[b + h] != Orig.Seq[e + h])
               uguali = 0;   /* un riferimento (<0) non eguaglia mai un dato (>=0) */
         if (uguali)
            trovato = 1;
         else
            b++;
      }
      if (trovato)
      {
         Comp.Seq[Comp.N] = -(Comp.N - b);
         Comp.N++;
         e = e + G;                       /* salta E e i 3 successivi */
      }
      else
      {
         Comp.Seq[Comp.N] = Orig.Seq[e];
         Comp.N++;
         e++;
      }
   }
   return Comp;
}
/*@end*/

void Stampa(TipoElenco L)
{
   int i;

   for (i = 0; i < L.N; i++)
      printf("%d ", L.Seq[i]);
   printf("(N=%d)\n", L.N);
}

int main()
{
   TipoElenco O;
   int i;

   scanf("%d", &O.N);
   for (i = 0; i < O.N; i++)
      scanf("%d", &O.Seq[i]);
   Stampa(Comprimi(O));
   return 0;
}
