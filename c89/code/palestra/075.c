/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

typedef struct {
   int n;
   int *v;
} Vettore;

Vettore *NuovoVettore(int n)
{
   Vettore *p;
   int i;

   p = malloc(sizeof(Vettore));
   if (p == NULL)
      return NULL;
   p->v = malloc(n * sizeof(int));
   if (p->v == NULL)
   {
      free(p);
      return NULL;
   }
   p->n = n;
   for (i = 0; i < n; i++)
      p->v[i] = 0;
   return p;
}

void LiberaVettore(Vettore *p)
{
   free(p->v);
   free(p);
}

Vettore *SommaVettori(Vettore *a, Vettore *b)
{
   Vettore *c;
   int i;

   c = NuovoVettore(a->n);
   if (c == NULL)
      return NULL;
   for (i = 0; i < a->n; i++)
      c->v[i] = a->v[i] + b->v[i];
   return c;
}

int main()
{
   Vettore *a, *b, *c;
   int n, i;

   scanf("%d", &n);
   a = NuovoVettore(n);
   b = NuovoVettore(n);
   if (a == NULL || b == NULL)
   {
      printf("memoria esaurita\n");
      if (a != NULL)
         LiberaVettore(a);
      if (b != NULL)
         LiberaVettore(b);
      return 0;
   }
   for (i = 0; i < n; i++)
      scanf("%d", &a->v[i]);
   for (i = 0; i < n; i++)
      scanf("%d", &b->v[i]);
   c = SommaVettori(a, b);
   if (c != NULL)
   {
      printf("%d", c->v[0]);
      for (i = 1; i < c->n; i++)
         printf(" %d", c->v[i]);
      printf("\n");
      LiberaVettore(c);
   }
   LiberaVettore(a);
   LiberaVettore(b);
   return 0;
}
/*@end*/
