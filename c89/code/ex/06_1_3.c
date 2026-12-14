/*@snip main*/
#include <stdio.h>
int main()
{
   int n, prod;

   prod = 1;                       /* prodotto vuoto: 1, non 0 */
   scanf("%d", &n);
   while (n != 0)
   {
      prod = prod * n;
      scanf("%d", &n);
   }
   printf("prodotto: %d\n", prod);
   return 0;
}
/*@end*/
