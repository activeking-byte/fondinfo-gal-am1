/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int info;
   struct EL *prox;
} ElemLista;

typedef ElemLista *ListaDiElem;

ListaDiElem InsInFondo(ListaDiElem Lista, int x)
{
   ElemLista *nuovo, *p;

   nuovo = malloc(sizeof(ElemLista));
   if (nuovo == NULL)
      return Lista;
   nuovo->info = x;
   nuovo->prox = NULL;
   if (Lista == NULL)
      return nuovo;
   p = Lista;
   while (p->prox != NULL)
      p = p->prox;
   p->prox = nuovo;
   return Lista;
}

ListaDiElem Ruota(ListaDiElem Lista, int k)
{
   ElemLista *p, *nuovaTesta;
   int n, i;

   n = 0;
   for (p = Lista; p != NULL; p = p->prox)
      n++;
   if (n == 0)
      return Lista;
   k = k % n;
   if (k == 0)
      return Lista;
   /* p diventa il k-esimo nodo, l'ultimo di quelli che passano in fondo */
   p = Lista;
   for (i = 1; i < k; i++)
      p = p->prox;
   nuovaTesta = p->prox;
   p->prox = NULL;
   p = nuovaTesta;
   while (p->prox != NULL)
      p = p->prox;
   p->prox = Lista;
   return nuovaTesta;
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
   ElemLista *p;

   while (Lista != NULL)
   {
      p = Lista;
      Lista = Lista->prox;
      free(p);
   }
   return NULL;
}

int main()
{
   FILE *f;
   ListaDiElem L;
   int x, k;

   f = fopen("valori.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire valori.txt\n");
      return 1;
   }
   scanf("%d", &k);
   L = NULL;
   while (fscanf(f, "%d", &x) == 1)
      L = InsInFondo(L, x);
   fclose(f);
   L = Ruota(L, k);
   Stampa(L);
   L = DeallocaLista(L);
   return 0;
}
/*@end*/
