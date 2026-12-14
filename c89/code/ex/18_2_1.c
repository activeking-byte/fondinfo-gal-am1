/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

/* Crea nello heap un int che vale v e ne restituisce l'indirizzo (NULL se manca memoria) */
int *NuovoInt(int v)
{
   int *p;
   p = malloc(sizeof(int));
   if (p != NULL)
      *p = v;
   return p;                       /* p muore qui, il blocco no */
}

int main(void)
{
   int *a, *b, x, y;
   scanf("%d %d", &x, &y);
   a = NuovoInt(x);
   b = NuovoInt(y);
   if (a != NULL && b != NULL)
      printf("%d\n", *a + *b);
   free(a);                        /* free(NULL) non fa nulla */
   free(b);
   return 0;
}
/*@end*/
