#include <stdio.h>
int main()
{
   int i;
   for (i = 0; i < 12; i++)
   {
      printf("%d ", i);
      if (i >= 5)
         i++;
   }
   printf("\n");
   return 0;
}
