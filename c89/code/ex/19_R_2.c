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

/* Nuova lista con i valori di A e di B, in ordine crescente; A e B restano intatte */
ListaDiElem Fondi(ListaDiElem A, ListaDiElem B)
{
   ListaDiElem R = NULL;

   while (A != NULL && B != NULL)   /* entrambe hanno ancora un valore corrente */
   {
      if (A->info <= B->info)
      {
         R = InsInFondo(R, A->info);
         A = A->prox;               /* avanza solo la lista da cui si e' copiato */
      }
      else
      {
         R = InsInFondo(R, B->info);
         B = B->prox;
      }
   }
   while (A != NULL)                /* il resto di quella non finita */
   {
      R = InsInFondo(R, A->info);
      A = A->prox;
   }
   while (B != NULL)
   {
      R = InsInFondo(R, B->info);
      B = B->prox;
   }
   return R;
}

int main()
{
   ListaDiElem A = NULL, B = NULL, R;
   int x;

   scanf("%d", &x);
   while (x >= 0)
   {
      A = InsInFondo(A, x);
      scanf("%d", &x);
   }
   scanf("%d", &x);
   while (x >= 0)
   {
      B = InsInFondo(B, x);
      scanf("%d", &x);
   }
   R = Fondi(A, B);
   Stampa(R);
   A = DeallocaLista(A);
   B = DeallocaLista(B);
   R = DeallocaLista(R);
   return 0;
}
/*@end*/
