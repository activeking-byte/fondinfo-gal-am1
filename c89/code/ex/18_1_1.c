/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
   int *p;
   p = malloc(sizeof(int));        /* un blocco senza nome, grande quanto un int */
   if (p == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   scanf("%d", p);                 /* p e' gia' un indirizzo: niente & */
   printf("%d\n", 2 * *p);
   free(p);
   p = NULL;
   return 0;
}
/*@end*/
