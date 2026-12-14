#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* 1 se x compare tra gli n elementi che iniziano da V[0], 0 altrimenti */
int Presente(int V[], int n, int x)
{
   if (n == 0)
      return 0;                    /* parte vuota: x non c'e' */
   if (V[0] == x)
      return 1;                    /* trovato: inutile guardare il resto */
   return Presente(V + 1, n - 1, x);
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i, x;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   if (Presente(V, n, x))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
