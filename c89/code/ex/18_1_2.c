/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
   int giorno, mese, anno;
} Data;

int main(void)
{
   Data *p;
   p = malloc(sizeof(Data));       /* spazio per tutta la struct */
   if (p == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   scanf("%d %d %d", &p->giorno, &p->mese, &p->anno);
   printf("%d/%d/%d\n", p->giorno, p->mese, p->anno);
   free(p);
   p = NULL;
   return 0;
}
/*@end*/
