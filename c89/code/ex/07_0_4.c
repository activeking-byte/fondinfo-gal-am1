/*@snip main*/
#include <stdio.h>
int main()
{
   int r, b;

   scanf("%d %d", &r, &b);
   while (r >= b)
   {
      printf("%d\n", r);
      r = r / b;
   }
   printf("%d\n", r);                 /* l'ultimo valore, minore di b */
   return 0;
}
/*@end*/
