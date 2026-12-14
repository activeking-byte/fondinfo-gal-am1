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
   ElemLista *n;
   int x;

   scanf("%d", &x);
   n = malloc(sizeof(ElemLista));
   if (n == NULL)
      return 0;
   n->info = x;
   n->prox = NULL;
   printf("%d\n", n->info);
   free(n);
   return 0;
}
/*@end*/
