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

/* Massimo di una lista non vuota */
int Massimo(ListaDiElem Lista)
{
   int m;

   m = Lista->info;                 /* il primo nodo e' il massimo parziale iniziale */
   Lista = Lista->prox;
   while (Lista != NULL)
   {
      if (Lista->info > m)
         m = Lista->info;
      Lista = Lista->prox;
   }
   return m;
}

/* Quanti nodi contengono Elem */
int Conta(ListaDiElem Lista, int Elem)
{
   int k;

   k = 0;
   while (Lista != NULL)
   {
      if (Lista->info == Elem)
         k++;
      Lista = Lista->prox;
   }
   return k;
}

ListaDiElem CancellaTutti(ListaDiElem Lista, int Elem)
{
   ElemLista *prec, *curs;
   while (Lista != NULL && Lista->info == Elem)
   {
      curs = Lista;
      Lista = Lista->prox;
      free(curs);
   }
   if (Lista == NULL)
      return NULL;
   prec = Lista;
   curs = Lista->prox;
   while (curs != NULL)
   {
      if (curs->info == Elem)
      {
         prec->prox = curs->prox;
         free(curs);
         curs = prec->prox;
      }
      else
      {
         prec = curs;
         curs = curs->prox;
      }
   }
   return Lista;
}

int main()
{
   ListaDiElem L = NULL;
   int x, m;

   scanf("%d", &x);
   while (x >= 0)
   {
      L = InsInFondo(L, x);
      scanf("%d", &x);
   }
   if (L == NULL)
      printf("lista vuota\n");
   else
   {
      m = Massimo(L);
      printf("massimo: %d, occorrenze: %d\n", m, Conta(L, m));
      L = CancellaTutti(L, m);
      Stampa(L);
   }
   L = DeallocaLista(L);
   return 0;
}
/*@end*/
