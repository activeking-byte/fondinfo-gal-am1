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
ListaDiElem InsInFondo(ListaDiElem Lista, int Elem)
{
   ElemLista *punt, *ultimo;
   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;
   punt->info = Elem;
   punt->prox = NULL;            /* sara' l'ultimo */
   if (Lista == NULL)
      return punt;               /* lista vuota: e' anche il primo */
   ultimo = Lista;
   while (ultimo->prox != NULL)  /* fermati SULL'ultimo nodo, non dopo */
      ultimo = ultimo->prox;
   ultimo->prox = punt;
   return Lista;                 /* il primo nodo non e' cambiato */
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
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
