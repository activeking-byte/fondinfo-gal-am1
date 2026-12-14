#include <stdio.h>

/*@snip main*/
void Divisione(int a, int b, int *pq, int *pr)
{
   *pq = 0;
   *pr = a;
   while (*pr >= b)        /* togli b finche' si puo' */
   {
      *pr = *pr - b;
      (*pq)++;             /* le parentesi servono: si incrementa il quoziente */
   }
}
/*@end*/

int main()
{
   int a, b, q, r;

   scanf("%d %d", &a, &b);
   Divisione(a, b, &q, &r);
   printf("%d %d\n", q, r);
   return 0;
}
