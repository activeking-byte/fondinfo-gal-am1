/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, primo, secondo;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   if (V[0] >= V[1])                /* stato iniziale dai primi due, in ordine */
   {
      primo = V[0];
      secondo = V[1];
   }
   else
   {
      primo = V[1];
      secondo = V[0];
   }
   for (i = 2; i < n; i++)
      if (V[i] > primo)
      {
         secondo = primo;           /* il vecchio primo scende */
         primo = V[i];
      }
      else if (V[i] > secondo)
         secondo = V[i];
   printf("primo %d secondo %d\n", primo, secondo);
   return 0;
}
/*@end*/
