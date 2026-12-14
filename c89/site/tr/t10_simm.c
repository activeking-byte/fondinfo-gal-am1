#include <stdio.h>
#define N 3
int main()
{
   int M[N][N] = {{1, 7, 5}, {7, 2, 4}, {5, 9, 3}};
   int i, j, simm;
   simm = 1;
   for (i = 1; i < N && simm; i++)
      for (j = 0; j < i && simm; j++)
         if (M[i][j] != M[j][i])
            simm = 0;
   printf("simmetrica: %d\n", simm);
   return 0;
}
