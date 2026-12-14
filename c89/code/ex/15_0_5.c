/*@snip tipo*/
#include <stdio.h>
#define MAXEL 100

typedef struct {
   int N;            /* numero di elementi significativi */
   int Seq[MAXEL];   /* significativi solo Seq[0] .. Seq[N-1] */
} Lista;
/*@end*/

/*@snip main*/
int Ultimo(Lista L)
{
   return L.Seq[L.N - 1];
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
   printf("%d\n", Ultimo(L));
   return 0;
}
/*@end*/
