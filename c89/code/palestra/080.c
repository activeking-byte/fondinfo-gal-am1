/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;

typedef ElemLista *ListaDiElem;

ListaDiElem InsInFondo(ListaDiElem Lista, int Elem)
{
   ElemLista *punt, *ultimo;

   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;
   punt->info = Elem;
   punt->prox = NULL;
   if (Lista == NULL)
      return punt;
   ultimo = Lista;
   while (ultimo->prox != NULL)
      ultimo = ultimo->prox;
   ultimo->prox = punt;
   return Lista;
}

void Stampa(ListaDiElem Lista)
{
   ElemLista *punt;

   punt = Lista;
   while (punt != NULL)
   {
      printf("%d -> ", punt->info);
      punt = punt->prox;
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

ListaDiElem ScambiaCoppie(ListaDiElem Lista)
{
   ElemLista *secondo;

   if (Lista == NULL || Lista->prox == NULL)
      return Lista;
   secondo = Lista->prox;
   Lista->prox = ScambiaCoppie(secondo->prox);
   secondo->prox = Lista;
   return secondo;
}

int main()
{
   ListaDiElem L = NULL;
   int v;

   scanf("%d", &v);
   while (v >= 0)
   {
      L = InsInFondo(L, v);
      scanf("%d", &v);
   }
   L = ScambiaCoppie(L);
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
/*@end*/
