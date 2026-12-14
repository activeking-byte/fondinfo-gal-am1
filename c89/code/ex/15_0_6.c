/*@snip tipo*/
#include <stdio.h>
#define MAXEL 100

typedef struct {
   int N;            /* numero di elementi significativi */
   int Seq[MAXEL];   /* significativi solo Seq[0] .. Seq[N-1] */
} Lista;
/*@end*/

/*@snip main*/
void TogliUltimo(Lista *pL)
{
   if (pL->N > 0)
      pL->N--;
}
/*@end*/

/*@snip dato*/
int main()
{
   Lista L;
   int n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &L.Seq[i]);
   L.N = n;
   TogliUltimo(&L);
   printf("N=%d\n", L.N);
   return 0;
}
/*@end*/
