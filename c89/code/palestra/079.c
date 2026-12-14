/*@snip main*/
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

ElemLista *DallaFine(ListaDiElem Lista, int k)
{
   ElemLista *avanti, *dietro;
   int i;

   avanti = Lista;
   for (i = 0; i < k && avanti != NULL; i++)
      avanti = avanti->prox;
   if (i < k)
      return NULL;
   dietro = Lista;
   while (avanti != NULL)
   {
      avanti = avanti->prox;
      dietro = dietro->prox;
   }
   return dietro;
}

int main()
{
   ListaDiElem L = NULL;
   ElemLista *p;
   int v, k;

   scanf("%d", &v);
   while (v >= 0)
   {
      L = InsInFondo(L, v);
      scanf("%d", &v);
   }
   scanf("%d", &k);
   p = DallaFine(L, k);
   if (p == NULL)
      printf("assente\n");
   else
      printf("%d\n", p->info);
   L = DeallocaLista(L);
   return 0;
}
/*@end*/
