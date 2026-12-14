/*@snip main*/
#include <stdio.h>

int Vince(char M[][3], char c)
{
   int i;

   for (i = 0; i < 3; i++)
   {
      if (M[i][0] == c && M[i][1] == c && M[i][2] == c)    /* riga i */
         return 1;
      if (M[0][i] == c && M[1][i] == c && M[2][i] == c)    /* colonna i */
         return 1;
   }
   if (M[0][0] == c && M[1][1] == c && M[2][2] == c)
      return 1;
   if (M[0][2] == c && M[1][1] == c && M[2][0] == c)
      return 1;
   return 0;
}

int main()
{
   char M[3][3];
   int i, j;

   for (i = 0; i < 3; i++)
      for (j = 0; j < 3; j++)
         scanf(" %c", &M[i][j]);
   if (Vince(M, 'X'))
      printf("vince X\n");
   else if (Vince(M, 'O'))
      printf("vince O\n");
   else
      printf("nessuno\n");
   return 0;
}
/*@end*/
