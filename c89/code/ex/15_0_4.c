/*@snip main*/
#include <stdio.h>

typedef struct {
   int x;
   int y;
} Punto;

int main()
{
   Punto p;
   Punto *pp;

   pp = &p;
   scanf("%d %d", &p.x, &p.y);
   printf("%d\n", pp->x + pp->y);
   return 0;
}
/*@end*/
