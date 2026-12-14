/*@snip main*/
#include <stdio.h>
int main()
{
   int N, B, R, L;

   scanf("%d%d", &N, &B);          /* N >= 1, B >= 2 */
   R = N;
   L = 0;
   while (R >= B)
   {
      R = R / B;                   /* si divide per la BASE */
      L++;
   }
   printf("log intero: %d\n", L);
   return 0;
}
/*@end*/
