/*@snip main*/
#include <stdio.h>

typedef struct {
   int x;
   int y;
} Punto;

int main()
{
   Punto p, q;

   scanf("%d %d", &p.x, &p.y);
   q = p;                  /* copia tutti i campi */
   q.x = 0;                /* cambia solo la copia */
   printf("p=(%d, %d) q=(%d, %d)\n", p.x, p.y, q.x, q.y);
   return 0;
}
/*@end*/
