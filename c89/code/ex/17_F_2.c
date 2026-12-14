#include <stdio.h>
#define MAXS 100

/*@snip main*/
/* 1 se S contiene almeno N (N >= 1) lettere minuscole consecutive.
   k = minuscole consecutive che terminano subito prima di S; 0 all'inizio */
int AlmenoN(char S[], int N, int k)
{
   if (k >= N)
      return 1;                    /* prima questo: la sequenza puo' finire sull'ultimo carattere */
   if (S[0] == '\0')
      return 0;
   if (S[0] >= 'a' && S[0] <= 'z')
      return AlmenoN(S + 1, N, k + 1);   /* la sequenza si allunga */
   return AlmenoN(S + 1, N, 0);          /* si interrompe */
}
/*@end*/

int main(void)
{
   char S[MAXS + 1];
   int N;
   scanf("%d %100s", &N, S);
   if (AlmenoN(S, N, 0))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
