#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;

typedef ElemLista *ListaDiElem;

void Stampa(ListaDiElem Lista)
{
   while (Lista != NULL)
   {
      printf("%d -> ", Lista->info);
      Lista = Lista->prox;
   }
   printf("NULL\n");
}

ListaDiElem DeallocaLista(ListaDiElem Lista)
{
   ElemLista *succ;
   while (Lista != NULL)
   {
      succ = Lista->prox;
      free(Lista);
      Lista = succ;
   }
   return NULL;
}

/*@snip main*/
ListaDiElem InsInOrdine(ListaDiElem Lista, int Elem)
{
   ElemLista *punt, *prec, *curs;
   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;
   punt->info = Elem;
   if (Lista == NULL || Elem < Lista->info)   /* va in testa */
   {
      punt->prox = Lista;
      return punt;
   }
   prec = Lista;                 /* qui prec->info <= Elem */
   curs = Lista->prox;
   while (curs != NULL && curs->info <= Elem)
   {
      prec = curs;
      curs = curs->prox;
   }
   punt->prox = curs;            /* 1. il nuovo nodo punta al successivo */
   prec->prox = punt;            /* 2. il precedente punta al nuovo nodo */
   return Lista;
}
/*@end*/

int main(void)
{
   ListaDiElem L = NULL;
   int x;
   scanf("%d", &x);
   while (x >= 0)
   {
      L = InsInOrdine(L, x);
      scanf("%d", &x);
   }
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
