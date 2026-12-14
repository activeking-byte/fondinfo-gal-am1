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
int LunghezzaRic(ListaDiElem Lista)
{
   if (Lista == NULL)
      return 0;
   return 1 + LunghezzaRic(Lista->prox);
}

int SommaRic(ListaDiElem Lista)
{
   if (Lista == NULL)
      return 0;
   return Lista->info + SommaRic(Lista->prox);
}

ElemLista *RicercaRic(ListaDiElem Lista, int Elem)
{
   if (Lista == NULL)
      return NULL;
   if (Lista->info == Elem)
      return Lista;
   return RicercaRic(Lista->prox, Elem);
}
/*@end*/

int main(void)
{
   ListaDiElem L = NULL;
   int x;
   scanf("%d", &x);
   while (x >= 0)
   {
      L = InsInTesta(L, x);
      scanf("%d", &x);
   }
   scanf("%d", &x);
   printf("%d %d ", LunghezzaRic(L), SommaRic(L));
   if (RicercaRic(L, x) != NULL)
      printf("trovato\n");
   else
      printf("assente\n");
   L = DeallocaLista(L);
   return 0;
}
