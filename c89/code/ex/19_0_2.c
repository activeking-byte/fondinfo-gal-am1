/*@snip tipi*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;      /* indirizzo del nodo successivo, NULL se ultimo */
} ElemLista;

typedef ElemLista *ListaDiElem;   /* una lista e' il puntatore al primo nodo */
/*@end*/

/*@snip main*/
int main()
{
   ElemLista *n1, *n2;
   int a, b;

   scanf("%d %d", &a, &b);
   n1 = malloc(sizeof(ElemLista));
   n2 = malloc(sizeof(ElemLista));
   if (n1 == NULL || n2 == NULL)
      return 0;
   n1->info = a;
   n2->info = b;
   n1->prox = n2;                /* il primo nodo punta al secondo */
   n2->prox = NULL;              /* il secondo e' l'ultimo */
   printf("%d -> %d\n", n1->info, n1->prox->info);
   free(n1);
   free(n2);
   return 0;
}
/*@end*/
