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
   while (Lista != NULL)
   {
      printf("%d -> ", Lista->info);
      Lista = Lista->prox;
   }
   printf("NULL\n");
}

/*@snip main*/
ListaDiElem CancellaTuttiRic(ListaDiElem Lista, int Elem)
{
   ElemLista *succ;
   if (Lista == NULL)
      return NULL;
   if (Lista->info == Elem)
   {
      succ = Lista->prox;
      free(Lista);
      return CancellaTuttiRic(succ, Elem);   /* il resto va ancora ripulito */
   }
   Lista->prox = CancellaTuttiRic(Lista->prox, Elem);
   return Lista;
}

ListaDiElem DeallocaListaRic(ListaDiElem Lista)
{
   if (Lista != NULL)
   {
      DeallocaListaRic(Lista->prox);   /* prima il seguito, poi il nodo */
      free(Lista);
   }
   return NULL;
}
/*@end*/

int main(void)
{
   ListaDiElem L = NULL;
   int x;
   scanf("%d", &x);
   while (x >= 0)
   {
      L = InsInFondo(L, x);
      scanf("%d", &x);
   }
   scanf("%d", &x);
   L = CancellaTuttiRic(L, x);
   Stampa(L);
   L = DeallocaListaRic(L);
   Stampa(L);
   return 0;
}
