/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct EL {
   int coef, esp;
   struct EL *prox;
} Termine;

typedef Termine *Polinomio;

Polinomio InsInFondo(Polinomio P, int coef, int esp)
{
   Termine *nuovo, *p;

   nuovo = malloc(sizeof(Termine));
   if (nuovo == NULL)
      return P;
   nuovo->coef = coef;
   nuovo->esp = esp;
   nuovo->prox = NULL;
   if (P == NULL)
      return nuovo;
   p = P;
   while (p->prox != NULL)
      p = p->prox;
   p->prox = nuovo;
   return P;
}

Polinomio Leggi()
{
   Polinomio P;
   int m, i, coef, esp;

   P = NULL;
   scanf("%d", &m);
   for (i = 0; i < m; i++)
   {
      scanf("%d %d", &coef, &esp);
      P = InsInFondo(P, coef, esp);
   }
   return P;
}

Polinomio Somma(Polinomio A, Polinomio B)
{
   Polinomio S;
   int coef, esp;

   S = NULL;
   while (A != NULL || B != NULL)
   {
      if (B == NULL || (A != NULL && A->esp > B->esp))
      {
         coef = A->coef;
         esp = A->esp;
         A = A->prox;
      }
      else if (A == NULL || B->esp > A->esp)
      {
         coef = B->coef;
         esp = B->esp;
         B = B->prox;
      }
      else
      {
         coef = A->coef + B->coef;
         esp = A->esp;
         A = A->prox;
         B = B->prox;
      }
      if (coef != 0)
         S = InsInFondo(S, coef, esp);
   }
   return S;
}

void Stampa(Polinomio P)
{
   if (P == NULL)
      printf("0");
   while (P != NULL)
   {
      printf("%dx^%d", P->coef, P->esp);
      if (P->prox != NULL)
         printf(" ");
      P = P->prox;
   }
   printf("\n");
}

Polinomio Dealloca(Polinomio P)
{
   Termine *p;

   while (P != NULL)
   {
      p = P;
      P = P->prox;
      free(p);
   }
   return NULL;
}

int main()
{
   Polinomio A, B, S;

   A = Leggi();
   B = Leggi();
   S = Somma(A, B);
   Stampa(S);
   A = Dealloca(A);
   B = Dealloca(B);
   S = Dealloca(S);
   return 0;
}
/*@end*/
