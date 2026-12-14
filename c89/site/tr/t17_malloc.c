#include <stdio.h>
#include <stdlib.h>
typedef struct { int info; } Cella;
int main()
{
   Cella *p, *q;
   p = malloc(sizeof(Cella));
   p->info = 7;
   q = p;
   q->info = q->info + 1;
   printf("%d\n", p->info);
   free(p);
   p = NULL;
   return 0;
}
