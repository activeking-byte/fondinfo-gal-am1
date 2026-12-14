/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int n, i, j, simm, ri, cj;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      for (j = 0; j < n; j++)
         scanf("%d", &M[i][j]);

   simm = 1;
   ri = 0;
   cj = 0;
   for (i = 1; i < n && simm; i++)
      for (j = 0; j < i && simm; j++)   /* solo sotto la diagonale */
         if (M[i][j] != M[j][i])
         {
            simm = 0;
            ri = i;                     /* salvati: i for incrementano ancora */
            cj = j;
         }
   if (simm)
      printf("simmetrica\n");
   else
      printf("non simmetrica in (%d,%d)\n", ri, cj);
   return 0;
}
/*@end*/
