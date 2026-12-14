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

ListaDiElem CancellaPrimo(ListaDiElem Lista)
{
   ElemLista *succ;
   if (Lista == NULL)
      return NULL;
   succ = Lista->prox;
   free(Lista);
   return succ;
}

/*@snip main*/
/* Elimina i nodi il cui valore e' maggiore di quello del nodo che li
   segue nella lista originale. Versione iterativa. */
ListaDiElem EliminaMaggiori(ListaDiElem Lista)
{
   ElemLista *prec, *curs;
   /* 1. finche' il primo nodo va eliminato, la lista cambia testa */
   while (Lista != NULL && Lista->prox != NULL && Lista->info > Lista->prox->info)
      Lista = CancellaPrimo(Lista);
   if (Lista == NULL)
      return NULL;
   /* 2. da qui il primo nodo resta: si scorre con prec e curs */
   prec = Lista;
   curs = Lista->prox;
   while (curs != NULL && curs->prox != NULL)   /* l'ultimo non si elimina mai */
   {
      if (curs->info > curs->prox->info)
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

/* Versione ricorsiva */
ListaDiElem EliminaMaggioriRic(ListaDiElem Lista)
{
   ElemLista *succ;
   if (Lista == NULL || Lista->prox == NULL)
      return Lista;                          /* 0 o 1 nodi: niente da eliminare */
   if (Lista->info > Lista->prox->info)      /* confronto fatto PRIMA della chiamata */
   {
      succ = Lista->prox;
      free(Lista);
      return EliminaMaggioriRic(succ);
   }
   Lista->prox = EliminaMaggioriRic(Lista->prox);   /* riaggancio */
   return Lista;
}
/*@end*/

int main(void)
{
   ListaDiElem A = NULL, B = NULL;
   int x;
   scanf("%d", &x);
   while (x >= 0)
   {
      A = InsInFondo(A, x);
      B = InsInFondo(B, x);
      scanf("%d", &x);
   }
   A = EliminaMaggiori(A);
   Stampa(A);
   B = EliminaMaggioriRic(B);
   Stampa(B);
   A = DeallocaLista(A);
   B = DeallocaLista(B);
   return 0;
}
