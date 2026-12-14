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
ListaDiElem InsInOrdineRic(ListaDiElem Lista, int Elem)
{
   if (Lista == NULL || Elem < Lista->info)
      return InsInTesta(Lista, Elem);      /* il nuovo nodo diventa il primo */
   Lista->prox = InsInOrdineRic(Lista->prox, Elem);   /* riaggancio */
   return Lista;
}

ListaDiElem InsInFondoRic(ListaDiElem Lista, int Elem)
{
   if (Lista == NULL)
      return InsInTesta(NULL, Elem);       /* lista di un solo nodo */
   Lista->prox = InsInFondoRic(Lista->prox, Elem);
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
      L = InsInOrdineRic(L, x);
      scanf("%d", &x);
   }
   Stampa(L);
   scanf("%d", &x);
   L = InsInFondoRic(L, x);
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
