#include <stdio.h>
#define DIM 10

/*@snip main*/
/* Valore in base b della parte S, sapendo che le cifre gia' lette valgono acc */
int Valore(char S[], int b, int acc)
{
   if (S[0] == '\0')
      return acc;                /* nessuna cifra rimasta: l'accumulatore e' il risultato */
   return Valore(S + 1, b, acc * b + (S[0] - '0'));
}
/*@end*/

int main()
{
   char S[DIM];
   int b;

   scanf("%d %9s", &b, S);
   printf("%d\n", Valore(S, b, 0));
   return 0;
}
