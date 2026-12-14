#include <stdio.h>
#define MAXN 100

/*@snip main*/
/* 1 se gli n elementi da V[0] si leggono uguali nei due versi */
int Palindromo(int V[], int n)
{
   if (n <= 1)
      return 1;                       /* 0 o 1 elementi */
   if (V[0] != V[n - 1])
      return 0;                       /* gli estremi sono diversi */
   return Palindromo(V + 1, n - 2);   /* toglie il primo e l'ultimo */
}
/*@end*/

int main(void)
{
   int V[MAXN], n, i;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   if (Palindromo(V, n))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
