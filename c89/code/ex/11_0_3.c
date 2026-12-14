/*@snip main*/
#include <stdio.h>
int main()
{
   int M[2][3];
   int i, j;

   for (i = 0; i < 2; i++)
      for (j = 0; j < 3; j++)
         scanf("%d", &M[i][j]);
   for (i = 0; i < 2; i++)
   {
      for (j = 0; j < 3; j++)
         printf("%d", M[i][j]);
      printf("\n");               /* fine riga: dopo il ciclo interno */
   }
   return 0;
}
/*@end*/
