#include <stdio.h>

/*@snip main*/
int MCD(int a, int b)
{
   int r;

   while (b != 0)
   {
      r = a % b;
      a = b;
      b = r;
   }
   return a;
}

void Riduci(int *pn, int *pd)
{
   int a, m;

   if (*pd < 0)            /* il segno va al numeratore */
   {
      *pn = -*pn;
      *pd = -*pd;
   }
   a = *pn;
   if (a < 0)
      a = -a;
   m = MCD(a, *pd);        /* MCD(0, d) = d: 0/d diventa 0/1 */
   *pn = *pn / m;
   *pd = *pd / m;
}
/*@end*/

int main()
{
   int n, d;

   scanf("%d %d", &n, &d);
   Riduci(&n, &d);
   printf("%d %d\n", n, d);
   return 0;
}
