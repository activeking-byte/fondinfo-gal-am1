#include <stdio.h>
#include <stdlib.h>
typedef struct EL { int info; struct EL *prox; } ElemLista;
typedef ElemLista *ListaDiElem;
ListaDiElem InsInTesta(ListaDiElem Lista, int Elem)
{
   ElemLista *punt;
   punt = malloc(sizeof(ElemLista));
   punt->info = Elem;
   punt->prox = Lista;
   return punt;
}
int main()
{
   ListaDiElem Lis = NULL;
   Lis = InsInTesta(Lis, 3);
   Lis = InsInTesta(Lis, 8);
   printf("%d %d\n", Lis->info, Lis->prox->info);
   return 0;
}
