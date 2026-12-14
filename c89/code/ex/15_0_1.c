/*@snip main*/
#include <stdio.h>

typedef struct {
   int x;
   int y;
} Punto;

int main()
{
   Punto p;

   scanf("%d %d", &p.x, &p.y);
   printf("(%d, %d)\n", p.x, p.y);
   return 0;
}
/*@end*/
