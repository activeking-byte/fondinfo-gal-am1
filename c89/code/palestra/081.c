/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;

typedef struct {
   ElemLista *testa, *coda;
} Coda;

void Accoda(Coda *pC, int x)
{
   ElemLista *nuovo;

   nuovo = malloc(sizeof(ElemLista));
   if (nuovo == NULL)
      return;
   nuovo->info = x;
   nuovo->prox = NULL;
   if (pC->coda == NULL)
      pC->testa = nuovo;
   else
      pC->coda->prox = nuovo;
   pC->coda = nuovo;
}

int Estrai(Coda *pC, int *px)
{
   ElemLista *primo;

   if (pC->testa == NULL)
      return 0;
   primo = pC->testa;
   *px = primo->info;
   pC->testa = primo->prox;
   if (pC->testa == NULL)
      pC->coda = NULL;
   free(primo);
   return 1;
}

int main()
{
   Coda C;
   int cmd, x;

   C.testa = NULL;
   C.coda = NULL;
   scanf("%d", &cmd);
   while (cmd != 0)
   {
      if (cmd == 1)
      {
         scanf("%d", &x);
         Accoda(&C, x);
      }
      else if (Estrai(&C, &x))
         printf("%d\n", x);
      else
         printf("vuota\n");
      scanf("%d", &cmd);
   }
   while (Estrai(&C, &x))
   {
      /* il valore estratto non serve: si libera solo il nodo */
   }
   return 0;
}
/*@end*/
