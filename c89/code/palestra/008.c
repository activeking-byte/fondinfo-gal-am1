/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b, c;

   scanf("%d %d %d", &a, &b, &c);
   if (a + b <= c || a + c <= b || b + c <= a)
      printf("impossibile\n");
   else if (a == b && b == c)
      printf("equilatero\n");
   else if (a == b || a == c || b == c)
      printf("isoscele\n");
   else
      printf("scaleno\n");
   return 0;
}
/*@end*/
