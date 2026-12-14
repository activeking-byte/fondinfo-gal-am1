#include <stdio.h>
#include <string.h>
#define DIM 100

/*@snip main*/
/* Coppie (S[i], S[j]), (S[i+1], S[j-1]), ... con caratteri diversi, per i <= j */
int Diversi(char S[], int i, int j)
{
   int d;

   if (i >= j)
      return 0;                  /* zero o un carattere: nessuna coppia */
   d = Diversi(S, i + 1, j - 1); /* coppie interne, salvate una volta sola */
   if (S[i] != S[j])
      return d + 1;
   return d;
}
/*@end*/

int main()
{
   char S[DIM];
   int d;

   scanf("%99s", S);
   d = Diversi(S, 0, (int) strlen(S) - 1);
   printf("%d\n", d);
   if (d == 0)
      printf("palindroma\n");
   else
      printf("non palindroma\n");
   return 0;
}
