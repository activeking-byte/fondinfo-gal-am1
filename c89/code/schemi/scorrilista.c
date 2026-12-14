/* Schema: scorrimento di una lista (lezione 19). */
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;
typedef ElemLista *ListaDiElem;

/*@snip fun*/
int Somma(ListaDiElem Lista)
{
   int s;
   ListaDiElem cur;
   s = 0;
   cur = Lista;                 /* si parte dal primo nodo */
   while (cur != NULL) {        /* NULL: la lista e' finita */
      s = s + cur->info;
      cur = cur->prox;          /* passo: al nodo successivo */
   }
   return s;
}
/*@end*/

ListaDiElem InsInTesta(ListaDiElem Lista, int Elem)
{
   ListaDiElem p;
   p = malloc(sizeof(ElemLista));
   if (p == NULL)
      return Lista;
   p->info = Elem;
   p->prox = Lista;
   return p;
}

int main()
{
   ListaDiElem L, q;
   L = NULL;
   printf("%d\n", Somma(L));
   L = InsInTesta(L, 3);
   L = InsInTesta(L, 4);
   L = InsInTesta(L, 5);
   printf("%d\n", Somma(L));
   while (L != NULL) {
      q = L->prox;
      free(L);
      L = q;
   }
   return 0;
}
