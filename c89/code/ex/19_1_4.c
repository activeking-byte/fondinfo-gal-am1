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
/* Indirizzo del primo nodo che contiene Elem, NULL se non c'e' */
ElemLista *Ricerca(ListaDiElem Lista, int Elem)
{
   ElemLista *p;
   p = Lista;
   while (p != NULL && p->info != Elem)   /* cortocircuito: p->info solo se p != NULL */
      p = p->prox;
   return p;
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
   if (Ricerca(L, x) != NULL)
      printf("trovato\n");
   else
      printf("assente\n");
   L = DeallocaLista(L);
   return 0;
}
