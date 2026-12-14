/*@snip tipi*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;      /* indirizzo del nodo successivo, NULL se ultimo */
} ElemLista;

typedef ElemLista *ListaDiElem;   /* una lista e' il puntatore al primo nodo */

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
/*@end*/

/*@snip main*/
ListaDiElem TogliPrimo(ListaDiElem Lista)
{
   ElemLista *succ;

   if (Lista == NULL)
      return NULL;
   succ = Lista->prox;           /* si salva il seguito prima della free */
   free(Lista);
   return succ;
}
/*@end*/

/*@snip dato*/
int main()
{
   ListaDiElem L = NULL;
   ElemLista *succ;
   int x;

   scanf("%d", &x);
   while (x >= 0)
   {
      L = InsInTesta(L, x);
      scanf("%d", &x);
   }
   L = TogliPrimo(L);
   Stampa(L);
   while (L != NULL)             /* libera i nodi rimasti */
   {
      succ = L->prox;
      free(L);
      L = succ;
   }
   return 0;
}
/*@end*/
