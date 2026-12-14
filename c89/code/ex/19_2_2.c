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
/* Elimina il primo nodo (se c'e') e restituisce la nuova lista */
ListaDiElem CancellaPrimo(ListaDiElem Lista)
{
   ElemLista *succ;
   if (Lista == NULL)
      return NULL;
   succ = Lista->prox;           /* salvato PRIMA della free */
   free(Lista);
   return succ;
}

/* Elimina la prima occorrenza di Elem (se c'e') */
ListaDiElem Cancella(ListaDiElem Lista, int Elem)
{
   ElemLista *prec, *curs;
   if (Lista == NULL)
      return NULL;
   if (Lista->info == Elem)
      return CancellaPrimo(Lista);
   prec = Lista;
   curs = Lista->prox;
   while (curs != NULL && curs->info != Elem)
   {
      prec = curs;
      curs = curs->prox;
   }
   if (curs != NULL)             /* trovato: scavalcalo e liberalo */
   {
      prec->prox = curs->prox;
      free(curs);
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
   L = Cancella(L, x);
   Stampa(L);
   L = CancellaPrimo(L);
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
