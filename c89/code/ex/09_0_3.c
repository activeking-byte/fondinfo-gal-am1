/*@snip main*/
#include <stdio.h>
int main()
{
   int V[5];
   int i;

   for (i = 0; i < 5; i++)
      scanf("%d", &V[i]);
   for (i = 0; i < 4; i++)
      V[i + 1] = V[i];                /* sovrascrive V[i + 1] prima di averlo copiato */
   for (i = 0; i < 5; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
