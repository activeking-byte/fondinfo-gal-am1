/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
   int giorno, mese, anno;
} Data;

Data *NuovaData(int g, int m, int a)
{
   Data *p;
   p = malloc(sizeof(Data));
   if (p != NULL)
   {
      p->giorno = g;
      p->mese = m;
      p->anno = a;
   }
   return p;
}

/* 1 se *d1 viene strettamente prima di *d2 */
int Precede(Data *d1, Data *d2)
{
   if (d1->anno != d2->anno)
      return d1->anno < d2->anno;
   if (d1->mese != d2->mese)
      return d1->mese < d2->mese;
   return d1->giorno < d2->giorno;
}

int main(void)
{
   Data *d1, *d2, *prima;
   int g, m, a;
   scanf("%d %d %d", &g, &m, &a);
   d1 = NuovaData(g, m, a);
   scanf("%d %d %d", &g, &m, &a);
   d2 = NuovaData(g, m, a);
   if (d1 != NULL && d2 != NULL)
   {
      prima = d1;                  /* a parita' si stampa la prima letta */
      if (Precede(d2, d1))
         prima = d2;
      printf("%d/%d/%d\n", prima->giorno, prima->mese, prima->anno);
   }
   free(d1);
   free(d2);
   return 0;
}
/*@end*/
