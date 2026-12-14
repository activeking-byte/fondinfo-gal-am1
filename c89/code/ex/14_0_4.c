#include <stdio.h>
#define C 3
#define MAXR 10

/*@snip main*/
int UltimoElemento(int M[][C], int righe)
{
   return M[righe - 1][C - 1];
}
/*@end*/

/*@snip dato*/
int main()
{
   int M[MAXR][C];
   int r, i, j;

   scanf("%d", &r);
   for (i = 0; i < r; i++)
      for (j = 0; j < C; j++)
         scanf("%d", &M[i][j]);
   printf("%d\n", UltimoElemento(M, r));
   return 0;
}
/*@end*/
