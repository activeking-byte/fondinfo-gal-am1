/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;      /* indirizzo del nodo successivo, NULL se ultimo */
} ElemLista;

typedef ElemLista *ListaDiElem;   /* una lista e' il puntatore al primo nodo */

ListaDiElem DeallocaLista(ListaDiElem Lista);   /* esercizio 2.4 */

ListaDiElem InsInTesta(ListaDiElem Lista, int Elem)
{
   ElemLista *punt;
   punt = malloc(sizeof(ElemLista));
   if (punt == NULL)
      return Lista;              /* memoria esaurita: lista invariata */
   punt->info = Elem;
   punt->prox = Lista;           /* vale anche per la lista vuota */
   return punt;                  /* il nuovo nodo e' il nuovo primo */
}

void Stampa(ListaDiElem Lista)
{
   ElemLista *punt;
   punt = Lista;
   while (punt != NULL)
   {
      printf("%d -> ", punt->info);
      punt = punt->prox;         /* avanza di un nodo */
   }
   printf("NULL\n");
}

int main(void)
{
   ListaDiElem L = NULL;         /* all'inizio la lista e' vuota */
   int x;
   scanf("%d", &x);
   while (x >= 0)
   {
      L = InsInTesta(L, x);
      scanf("%d", &x);
   }
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
/*@end*/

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

