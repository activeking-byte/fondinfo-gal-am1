/*@snip main*/
#include <stdio.h>

int main()
{
   int a, b;
   int *pmax;

   scanf("%d %d", &a, &b);
   pmax = NULL;            /* per ora non punta a nessuno dei due */
   if (a > b)
      pmax = &a;
   else if (b > a)
      pmax = &b;
   if (pmax == NULL)
      printf("uguali\n");
   else
   {
      printf("%d\n", *pmax);
      *pmax = 0;           /* azzera la variabile scelta, qualunque sia */
   }
   printf("%d %d\n", a, b);
   return 0;
}
/*@end*/
