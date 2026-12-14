/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int main()
{
   int *p, *q;
   int x;

   p = malloc(sizeof(int));
   if (p == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   q = p;                  /* un solo blocco, due puntatori */
   scanf("%d", &x);
   *q = 2 * x;
   printf("%d\n", *p);
   free(p);                /* una sola free */
   p = NULL;
   q = NULL;
   return 0;
}
/*@end*/
