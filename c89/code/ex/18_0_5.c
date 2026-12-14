/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct {
   int x;
   int y;
} Punto;

int main()
{
   Punto *p;
   int a, b;

   p = malloc(sizeof(Punto));
   if (p == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   scanf("%d %d", &a, &b);
   p->x = a;
   p->y = b;
   printf("%d\n", p->x + p->y);
   free(p);
   p = NULL;
   return 0;
}
/*@end*/
