#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* 1 se i primi n elementi di V sono in ordine non decrescente, 0 altrimenti */
int Ordinato(int V[], int n)
{
   if (n <= 1)
      return 1;                  /* 0 o 1 elementi: nessuna coppia da guardare */
   if (V[n - 2] > V[n - 1])
      return 0;                  /* l'ultima coppia e' fuori ordine */
   return Ordinato(V, n - 1);
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   if (Ordinato(V, n))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
