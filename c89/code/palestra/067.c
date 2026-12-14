/*@snip main*/
#include <stdio.h>
#define DIM 11

int Cammini(char M[][DIM], int r, int c, int R, int C)
{
   if (r >= R || c >= C || M[r][c] == '#')
      return 0;
   if (r == R - 1 && c == C - 1)
      return 1;
   return Cammini(M, r + 1, c, R, C) + Cammini(M, r, c + 1, R, C);
}

int main()
{
   char M[DIM][DIM];
   int R, C, i;

   scanf("%d %d", &R, &C);
   for (i = 0; i < R; i++)
      scanf("%10s", M[i]);
   printf("%d\n", Cammini(M, 0, 0, R, C));
   return 0;
}
/*@end*/
