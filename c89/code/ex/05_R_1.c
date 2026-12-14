/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b, passo, c;
   double f;

   scanf("%d %d %d", &a, &b, &passo);
   for (c = a; c <= b; c = c + passo)
   {
      f = c * 9.0 / 5 + 32;         /* 9.0 rende reale tutta l'espressione */
      printf("%d %.2f\n", c, f);
   }
   return 0;
}
/*@end*/
