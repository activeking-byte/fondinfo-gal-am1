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

/*@snip main*/
ListaDiElem DeallocaLista(ListaDiElem Lista)
{
   ElemLista *succ;
   while (Lista != NULL)
   {
      succ = Lista->prox;        /* salva il seguito PRIMA della free */
      free(Lista);
      Lista = succ;
   }
   return NULL;                  /* la lista vuota, da assegnare al chiamante */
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
   Stampa(L);
   L = DeallocaLista(L);
   Stampa(L);
   return 0;
}
