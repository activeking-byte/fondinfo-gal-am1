/*@snip main*/
#include <stdio.h>
#include <string.h>
#define DIM 100

int Comprimi(char S[], char R[])
{
   int i, k, n;

   i = 0;                           /* indice di lettura in S */
   k = 0;                           /* indice di scrittura in R */
   while (S[i] != '\0')
   {
      n = 1;                        /* lunghezza della corsa che comincia in i */
      while (S[i + n] == S[i])      /* il '\0' ferma il ciclo: non e' uguale a nessuna lettera */
         n++;
      R[k] = S[i];
      R[k + 1] = '0' + n;
      k = k + 2;
      i = i + n;
   }
   R[k] = '\0';
   return k;
}

int main()
{
   char S[DIM], R[2 * DIM];
   int k;

   scanf("%99s", S);
   k = Comprimi(S, R);
   printf("%s\n", R);
   printf("risparmio: %d\n", (int) strlen(S) - k);
   return 0;
}
/*@end*/
