/*@snip main*/
#include <stdio.h>
#define MAXEL 100

typedef struct {
   int N;
   char Seq[MAXEL];
} Pila;

void Push(Pila *pP, char c)
{
   pP->Seq[pP->N] = c;
   pP->N++;
}

char Pop(Pila *pP)
{
   pP->N--;
   return pP->Seq[pP->N];
}

int Bilanciata(char S[])
{
   Pila P;
   int i;
   char c;

   P.N = 0;
   for (i = 0; S[i] != '\0'; i++)
   {
      if (S[i] == '(' || S[i] == '[')
         Push(&P, S[i]);
      else
      {
         if (P.N == 0)
            return 0;                /* chiusura senza apertura */
         c = Pop(&P);
         if ((S[i] == ')' && c != '(') || (S[i] == ']' && c != '['))
            return 0;                /* tipo sbagliato */
      }
   }
   return P.N == 0;                  /* non devono restare aperture */
}

int main()
{
   char S[100];

   scanf("%99s", S);
   if (Bilanciata(S))
      printf("bilanciata\n");
   else
      printf("non bilanciata\n");
   return 0;
}
/*@end*/
