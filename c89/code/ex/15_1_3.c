#include <stdio.h>

/*@snip main*/
typedef struct {
   int x;
   int y;
} Punto;

void Trasla(Punto *pp, int dx, int dy)
{
   pp->x = pp->x + dx;     /* pp->x e' (*pp).x */
   pp->y = pp->y + dy;
}
/*@end*/

int main()
{
   Punto P;
   int dx, dy;

   scanf("%d %d %d %d", &P.x, &P.y, &dx, &dy);
   Trasla(&P, dx, dy);
   printf("%d %d\n", P.x, P.y);
   return 0;
}
