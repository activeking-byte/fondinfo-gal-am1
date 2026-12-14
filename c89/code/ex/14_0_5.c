#include <stdio.h>

/*@snip main*/
void Quadrato(int x, int *ris)
{
   *ris = x * x;
}
/*@end*/

/*@snip dato*/
int main()
{
   int n, q;

   scanf("%d", &n);
   Quadrato(n, &q);
   printf("%d\n", q);
   return 0;
}
/*@end*/
