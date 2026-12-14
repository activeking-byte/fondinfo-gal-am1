/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;

typedef ElemLista *ListaDiElem;

ListaDiElem InsInTesta(ListaDiElem Lista, int Elem)
{
   ElemLista *punt;

   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;
   punt->info = Elem;
   punt->prox = Lista;
   return punt;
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

ListaDiElem InsDopo(ListaDiElem Lista, int x, int y)
{
   ElemLista *cur, *nuovo;

   cur = Lista;
   while (cur != NULL && cur->info != x)
      cur = cur->prox;
   if (cur == NULL)
      return Lista;
   nuovo = malloc(sizeof(ElemLista));
   if (nuovo == NULL)
      return Lista;
   nuovo->info = y;
   nuovo->prox = cur->prox;
   cur->prox = nuovo;
   return Lista;
}

int main()
{
   ListaDiElem L = NULL;
   int v, x, y;

   scanf("%d", &v);
   while (v >= 0)
   {
      L = InsInTesta(L, v);
      scanf("%d", &v);
   }
   scanf("%d %d", &x, &y);
   L = InsDopo(L, x, y);
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
/*@end*/
