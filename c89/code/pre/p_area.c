/*@snip main*/
#include <stdio.h>
#define D 6
int main()
{
   int IM[D][D] = {{0,0,0,0,0,0}, {0,1,1,1,0,0}, {0,1,1,1,1,0},
                   {0,1,1,1,1,0}, {0,0,1,1,0,0}, {0,0,0,0,0,0}};
   int i, j, area, perimetro;

   area = 0;
   perimetro = 0;
   for (i = 1; i < D - 1; i++)       /* nessun 1 sul bordo: i vicini esistono */
      for (j = 1; j < D - 1; j++)
         if (IM[i][j] == 1)
         {
            area++;
            if (IM[i - 1][j] == 0 || IM[i + 1][j] == 0 ||
                IM[i][j - 1] == 0 || IM[i][j + 1] == 0)
               perimetro++;
         }
   printf("area %d perimetro %d\n", area, perimetro);
   return 0;
}
/*@end*/
