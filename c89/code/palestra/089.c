/*@snip main*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct EL {
   char nome[20];
   struct EL *prox;
} ElemLista;

int main()
{
   FILE *f;
   ElemLista *ultimo, *nuovo, *prec, *vittima;
   char nome[20];
   int k, i, n;

   f = fopen("giro.txt", "r");
   if (f == NULL)
   {
      printf("impossibile aprire giro.txt\n");
      return 1;
   }
   scanf("%d", &k);
   /* lista circolare: l'ultimo nodo punta al primo */
   ultimo = NULL;
   n = 0;
   while (fscanf(f, "%19s", nome) == 1)
   {
      nuovo = malloc(sizeof(ElemLista));
      if (nuovo == NULL)
         break;
      strcpy(nuovo->nome, nome);
      if (ultimo == NULL)
         nuovo->prox = nuovo;
      else
      {
         nuovo->prox = ultimo->prox;
         ultimo->prox = nuovo;
      }
      ultimo = nuovo;
      n++;
   }
   fclose(f);
   if (n == 0)
   {
      printf("nessun nome\n");
      return 0;
   }
   /* prec precede sempre il nodo da cui si riprende a contare */
   prec = ultimo;
   while (prec->prox != prec)
   {
      for (i = 1; i < k; i++)
         prec = prec->prox;
      vittima = prec->prox;
      printf("%s\n", vittima->nome);
      prec->prox = vittima->prox;
      free(vittima);
   }
   printf("vincitore: %s\n", prec->nome);
   free(prec);
   return 0;
}
/*@end*/
