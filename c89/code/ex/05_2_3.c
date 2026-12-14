/*@snip main*/
#include <stdio.h>
int main()
{
   int B, L, p;

   scanf("%d%d", &B, &L);
   p = 1;
   while (p * B <= L)              /* controlla il valore SUCCESSIVO */
      p = p * B;
   printf("%d\n", p);
   return 0;
}
/*@end*/
