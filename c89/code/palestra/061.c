/*@snip main*/
#include <stdio.h>
#define MAXEL 50

typedef struct {
   int N;
   int Seq[MAXEL];
} Pila;

void Push(Pila *pP, int v)
{
   pP->Seq[pP->N] = v;
   pP->N++;
}

int Pop(Pila *pP)
{
   pP->N--;
   return pP->Seq[pP->N];
}

int main()
{
   char S[51];
   Pila P;
   int i, a, b;

   P.N = 0;
   scanf("%50s", S);
   for (i = 0; S[i] != '\0'; i++)
   {
      if (S[i] >= '0' && S[i] <= '9')
         Push(&P, S[i] - '0');
      else
      {
         b = Pop(&P);                /* l'ultimo inserito e' l'operando di destra */
         a = Pop(&P);
         if (S[i] == '+')
            Push(&P, a + b);
         else if (S[i] == '-')
            Push(&P, a - b);
         else
            Push(&P, a * b);
      }
   }
   printf("%d\n", Pop(&P));
   return 0;
}
/*@end*/
