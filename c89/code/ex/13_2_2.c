#include <stdio.h>

void Scambia(int *p, int *q)
{
   int aux;

   aux = *p;
   *p = *q;
   *q = aux;
}

void Ordina2(int *p, int *q)
{
   if (*p > *q)
      Scambia(p, q);
}

/*@snip main*/
void Ordina3(int *pa, int *pb, int *pc)
{
   Ordina2(pa, pb);
   Ordina2(pb, pc);        /* ora il massimo e' in *pc */
   Ordina2(pa, pb);        /* sistema i due rimasti */
}
/*@end*/

int main()
{
   int a, b, c;

   scanf("%d %d %d", &a, &b, &c);
   Ordina3(&a, &b, &c);
   printf("%d %d %d\n", a, b, c);
   return 0;
}
