/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
   int *V, n, i;
   scanf("%d", &n);
   V = malloc(n * sizeof(int));    /* n elementi, n noto solo ora */
   if (V == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);          /* si usa come un array qualsiasi */
   printf("%d", V[n - 1]);
   for (i = n - 2; i >= 0; i--)
      printf(" %d", V[i]);
   printf("\n");
   free(V);
   V = NULL;
   return 0;
}
/*@end*/
