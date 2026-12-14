/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   for (j = 0; j < c; j++)          /* una riga di output per colonna */
   {
      for (i = 0; i < r; i++)
      {
         if (i > 0)
            printf(" ");
         printf("%d", M[i][j]);
      }
      printf("\n");
   }
   return 0;
}
/*@end*/
