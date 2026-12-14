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
int Somma(ListaDiElem Lista)
{
   ElemLista *p;
   int s;
   s = 0;
   for (p = Lista; p != NULL; p = p->prox)
      s = s + p->info;
   return s;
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
   printf("%d\n", Somma(L));
   L = DeallocaLista(L);
   return 0;
}
