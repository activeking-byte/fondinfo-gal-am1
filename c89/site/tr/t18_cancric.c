#include <stdio.h>
#include <stdlib.h>
typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;
typedef ElemLista *ListaDiElem;
ListaDiElem Cancella(ListaDiElem Lista, int Elem)
{
   ElemLista *punt;
   if (Lista == NULL)
      return NULL;
   if (Lista->info == Elem)
   {
      punt = Lista->prox;
      free(Lista);
      return punt;
   }
   Lista->prox = Cancella(Lista->prox, Elem);
   return Lista;
}
ListaDiElem InsInTesta(ListaDiElem Lista, int Elem)
{
   ElemLista *punt;
   punt = malloc(sizeof(ElemLista));
   punt->info = Elem;
   punt->prox = Lista;
   return punt;
}
int main()
{
   ListaDiElem L = NULL;
   L = InsInTesta(L, 9);
   L = InsInTesta(L, 6);
   L = InsInTesta(L, 4);
   L = Cancella(L, 6);
   printf("%d %d\n", L->info, L->prox->info);
   return 0;
}
