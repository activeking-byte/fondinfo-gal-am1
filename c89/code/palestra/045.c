/*@snip main*/
#include <stdio.h>

int Segno(int x)
{
   if (x < 0)
      return -1;
   if (x > 0)
      return 1;
   return 0;
}

int main()
{
   int a, b, s;

   scanf("%d %d", &a, &b);
   s = Segno(a) * Segno(b);
   if (s > 0)
      printf("positivo\n");
   else if (s < 0)
      printf("negativo\n");
   else
      printf("nullo\n");
   return 0;
}
/*@end*/
