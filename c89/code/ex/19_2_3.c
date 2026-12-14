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
/* Elimina tutti i nodi che contengono Elem */
ListaDiElem CancellaTutti(ListaDiElem Lista, int Elem)
{
   ElemLista *prec, *curs;
   while (Lista != NULL && Lista->info == Elem)   /* prima i nodi in testa */
   {
      curs = Lista;
      Lista = Lista->prox;
      free(curs);
   }
   if (Lista == NULL)
      return NULL;
   prec = Lista;                 /* da qui il primo nodo non cambia piu' */
   curs = Lista->prox;
   while (curs != NULL)
   {
      if (curs->info == Elem)
      {
         prec->prox = curs->prox;
         free(curs);
         curs = prec->prox;      /* prec resta fermo */
      }
      else
      {
         prec = curs;
         curs = curs->prox;
      }
   }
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
      L = InsInFondo(L, x);
      scanf("%d", &x);
   }
   scanf("%d", &x);
   L = CancellaTutti(L, x);
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
