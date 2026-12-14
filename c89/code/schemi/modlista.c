/* Schema: inserimento e cancellazione in una lista (lezione 19). */
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;
typedef ElemLista *ListaDiElem;

/*@snip ins*/
ListaDiElem InsInOrdine(ListaDiElem Lista, int Elem)
{
   ListaDiElem nuovo, prec, cur;
   nuovo = malloc(sizeof(ElemLista));
   if (nuovo == NULL)
      return Lista;
   nuovo->info = Elem;
   prec = NULL;
   cur = Lista;
   while (cur != NULL && cur->info < Elem) {   /* fermati sul primo >= Elem */
      prec = cur;
      cur = cur->prox;
   }
   nuovo->prox = cur;            /* prima si aggancia il resto... */
   if (prec == NULL)
      return nuovo;              /* ...in testa: cambia il primo nodo */
   prec->prox = nuovo;           /* ...altrimenti dopo prec */
   return Lista;
}
/*@end*/

/*@snip canc*/
ListaDiElem Cancella(ListaDiElem Lista, int Elem)
{
   ListaDiElem prec, cur;
   prec = NULL;
   cur = Lista;
   while (cur != NULL && cur->info != Elem) {
      prec = cur;
      cur = cur->prox;
   }
   if (cur == NULL)
      return Lista;              /* non c'e': niente da fare */
   if (prec == NULL)
      Lista = cur->prox;         /* era il primo */
   else
      prec->prox = cur->prox;    /* si scavalca cur */
   free(cur);                    /* solo dopo averlo staccato */
   return Lista;
}
/*@end*/

void Stampa(ListaDiElem L)
{
   while (L != NULL) {
      printf("%d ", L->info);
      L = L->prox;
   }
   printf("\n");
}

int main()
{
   ListaDiElem L;
   L = NULL;
   L = InsInOrdine(L, 5);
   L = InsInOrdine(L, 2);
   L = InsInOrdine(L, 8);
   L = InsInOrdine(L, 6);
   Stampa(L);
   L = Cancella(L, 2);
   L = Cancella(L, 6);
   L = Cancella(L, 9);
   Stampa(L);
   L = Cancella(L, 5);
   L = Cancella(L, 8);
   Stampa(L);
   return 0;
}
