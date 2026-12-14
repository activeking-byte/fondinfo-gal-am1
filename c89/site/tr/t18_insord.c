#include <stdio.h>
#include <stdlib.h>
typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;
typedef ElemLista *ListaDiElem;
ListaDiElem InsInOrdine(ListaDiElem Lista, int Elem)
{
   ElemLista *punt, *prec, *curs;
   punt = malloc(sizeof(ElemLista));
   punt->info = Elem;
   if (Lista == NULL || Elem < Lista->info)
   {
      punt->prox = Lista;
      return punt;
   }
   prec = Lista;
   curs = Lista->prox;
   while (curs != NULL && curs->info <= Elem)
   {
      prec = curs;
      curs = curs->prox;
   }
   punt->prox = curs;
   prec->prox = punt;
   return Lista;
}
int main()
{
   ListaDiElem L = NULL;
   L = InsInOrdine(L, 5);
   L = InsInOrdine(L, 9);
   L = InsInOrdine(L, 2);
   L = InsInOrdine(L, 7);
   printf("%d\n", L->info);
   return 0;
}
