/*@snip main*/
#include <stdio.h>
int main()
{
   int M, N, Q, R;

   scanf("%d%d", &M, &N);          /* M >= 0, N > 0 */
   R = M;
   Q = 0;
   while (R >= N)                  /* posso sottrarre N ancora una volta? */
   {
      R = R - N;
      Q = Q + 1;
   }
   printf("quoziente %d resto %d\n", Q, R);
   return 0;
}
/*@end*/
