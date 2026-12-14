#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* Posizione (nell'array completo) della prima occorrenza di x, o -1.
   pos = posizione di V[0] nell'array completo; 0 alla chiamata esterna */
int Posizione(int V[], int n, int x, int pos)
{
   if (n == 0)
      return -1;
   if (V[0] == x)
      return pos;
   return Posizione(V + 1, n - 1, x, pos + 1);
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i, x;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   printf("%d\n", Posizione(V, n, x, 0));
   return 0;
}
