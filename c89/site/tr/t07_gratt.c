#include <stdio.h>
#define DIM 6
int main()
{
   int GR[DIM] = {2, 5, 1, 6, 4, 8};
   int ILL[DIM];
   int i, ombra;
   ombra = 0;
   for (i = 0; i < DIM; i++)
   {
      if (GR[i] > ombra)
      {
         ILL[i] = GR[i];
         ombra = GR[i];
      }
      else
         ILL[i] = 0;
   }
   for (i = 0; i < DIM; i++)
      printf("%d ", ILL[i]);
   printf("\n");
   return 0;
}
